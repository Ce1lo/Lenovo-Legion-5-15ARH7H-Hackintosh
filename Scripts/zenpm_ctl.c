#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Verified AMDZenPMUserClient::sMethods selectors (AMDZenPM.kext 1.0.0)
enum {
    kSelectorSetBoost      = 3, // scalarIn=1: 0=off, 1=on
    kSelectorSetPerfLimits = 4, // scalarIn=2: minPerf, maxPerf (0..255)
    kSelectorSetEPP        = 5, // scalarIn=1: epp (0..255)
};

static int parse_u32_range(const char *str, uint32_t min_val, uint32_t max_val, uint32_t *out) {
    if (!str || !*str) return 0;
    errno = 0;
    char *end = NULL;
    unsigned long val = strtoul(str, &end, 10);
    if (errno != 0 || !end || *end != '\0') return 0;
    if (val < min_val || val > max_val) return 0;
    *out = (uint32_t)val;
    return 1;
}

static io_connect_t open_zenpm(void) {
    CFMutableDictionaryRef matching = IOServiceMatching("AMDZenPM");
    if (!matching) {
        fprintf(stderr, "zenpm-ctl: IOServiceMatching(\"AMDZenPM\") failed\n");
        return IO_OBJECT_NULL;
    }
    io_service_t service = IOServiceGetMatchingService(kIOMainPortDefault, matching);
    if (service == IO_OBJECT_NULL) {
        fprintf(stderr, "zenpm-ctl: AMDZenPM service not found\n");
        return IO_OBJECT_NULL;
    }
    io_connect_t conn = IO_OBJECT_NULL;
    kern_return_t kr = IOServiceOpen(service, mach_task_self(), 0, &conn);
    IOObjectRelease(service);
    if (kr != KERN_SUCCESS || conn == IO_OBJECT_NULL) {
        fprintf(stderr, "zenpm-ctl: IOServiceOpen failed: 0x%x\n", (unsigned)kr);
        return IO_OBJECT_NULL;
    }
    return conn;
}

static int call_set_scalar1(io_connect_t conn, uint32_t selector, uint64_t value, const char *name) {
    uint64_t input[1] = { value };
    kern_return_t kr = IOConnectCallScalarMethod(conn, selector, input, 1, NULL, NULL);
    if (kr != KERN_SUCCESS) {
        fprintf(stderr, "zenpm-ctl: %s(%llu) failed: 0x%x\n", name, (unsigned long long)value, (unsigned)kr);
        return 0;
    }
    return 1;
}

static int call_set_limits(io_connect_t conn, uint64_t min_perf, uint64_t max_perf) {
    uint64_t input[2] = { min_perf, max_perf };
    kern_return_t kr = IOConnectCallScalarMethod(conn, kSelectorSetPerfLimits, input, 2, NULL, NULL);
    if (kr != KERN_SUCCESS) {
        fprintf(stderr, "zenpm-ctl: setPerfLimits(%llu, %llu) failed: 0x%x\n",
                (unsigned long long)min_perf, (unsigned long long)max_perf, (unsigned)kr);
        return 0;
    }
    return 1;
}

static void usage(FILE *out) {
    fprintf(out,
            "Usage:\n"
            "  zenpm-ctl boost <0|1>\n"
            "  zenpm-ctl epp <0..255>\n"
            "  zenpm-ctl limits <min 0..255> <max 0..255>\n"
            "  zenpm-ctl apply [--boost <0|1>] [--epp <0..255>] [--min-perf <0..255>] [--max-perf <0..255>]\n");
}

int main(int argc, char **argv) {
    if (argc < 2) {
        usage(stderr);
        return 2;
    }

    int has_boost = 0, has_epp = 0, has_min = 0, has_max = 0;
    uint32_t boost_val = 0, epp_val = 0, min_val = 0, max_val = 0;

    if (strcmp(argv[1], "boost") == 0) {
        if (argc != 3 || !parse_u32_range(argv[2], 0, 1, &boost_val)) {
            usage(stderr);
            return 2;
        }
        has_boost = 1;
    } else if (strcmp(argv[1], "epp") == 0) {
        if (argc != 3 || !parse_u32_range(argv[2], 0, 255, &epp_val)) {
            usage(stderr);
            return 2;
        }
        has_epp = 1;
    } else if (strcmp(argv[1], "limits") == 0) {
        if (argc != 4 ||
            !parse_u32_range(argv[2], 0, 255, &min_val) ||
            !parse_u32_range(argv[3], 0, 255, &max_val) ||
            min_val > max_val) {
            usage(stderr);
            return 2;
        }
        has_min = has_max = 1;
    } else if (strcmp(argv[1], "apply") == 0) {
        for (int i = 2; i < argc; i++) {
            if (strcmp(argv[i], "--boost") == 0 && i + 1 < argc) {
                if (!parse_u32_range(argv[++i], 0, 1, &boost_val)) {
                    fprintf(stderr, "zenpm-ctl: invalid --boost value (expected 0 or 1)\n");
                    return 2;
                }
                has_boost = 1;
            } else if (strcmp(argv[i], "--epp") == 0 && i + 1 < argc) {
                if (!parse_u32_range(argv[++i], 0, 255, &epp_val)) {
                    fprintf(stderr, "zenpm-ctl: invalid --epp value (expected 0..255)\n");
                    return 2;
                }
                has_epp = 1;
            } else if (strcmp(argv[i], "--min-perf") == 0 && i + 1 < argc) {
                if (!parse_u32_range(argv[++i], 0, 255, &min_val)) {
                    fprintf(stderr, "zenpm-ctl: invalid --min-perf value (expected 0..255)\n");
                    return 2;
                }
                has_min = 1;
            } else if (strcmp(argv[i], "--max-perf") == 0 && i + 1 < argc) {
                if (!parse_u32_range(argv[++i], 0, 255, &max_val)) {
                    fprintf(stderr, "zenpm-ctl: invalid --max-perf value (expected 0..255)\n");
                    return 2;
                }
                has_max = 1;
            } else {
                usage(stderr);
                return 2;
            }
        }
        if (!has_boost && !has_epp && !has_min && !has_max) {
            usage(stderr);
            return 2;
        }
        if (has_min != has_max) {
            fprintf(stderr, "zenpm-ctl: --min-perf and --max-perf must be specified together\n");
            return 2;
        }
        if (has_min && min_val > max_val) {
            fprintf(stderr, "zenpm-ctl: min-perf (%u) > max-perf (%u)\n", min_val, max_val);
            return 2;
        }
    } else {
        usage(stderr);
        return 2;
    }

    io_connect_t conn = open_zenpm();
    if (conn == IO_OBJECT_NULL) {
        return 1;
    }

    int ok = 1;
    if (ok && has_boost) {
        ok = call_set_scalar1(conn, kSelectorSetBoost, boost_val, "setBoost");
    }
    if (ok && has_epp) {
        ok = call_set_scalar1(conn, kSelectorSetEPP, epp_val, "setEPP");
    }
    if (ok && has_min && has_max) {
        ok = call_set_limits(conn, min_val, max_val);
    }

    IOServiceClose(conn);
    if (!ok) return 1;

    printf("ok");
    if (has_boost) printf(" boost=%u", boost_val);
    if (has_epp) printf(" epp=%u", epp_val);
    if (has_min && has_max) printf(" limits=%u..%u", min_val, max_val);
    printf("\n");
    return 0;
}
