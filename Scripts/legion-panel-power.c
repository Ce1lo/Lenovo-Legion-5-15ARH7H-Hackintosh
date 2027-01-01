// legion-panel-power: Disconnect/reconnect internal laptop display via
// CGSConfigureDisplayEnabled (cuts eDP head + WindowServer compositing + mouse trap)
// and/or toggle AppleBacklightDisplay dsyp power state (0=Off, 2=On).
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/graphics/IOGraphicsLib.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef CGError (*CGSConfigureDisplayEnabledFn)(CGDisplayConfigRef config, CGDirectDisplayID display, bool enabled);

static int count_external_displays(void) {
    CGDirectDisplayID ids[16];
    uint32_t count = 0;
    if (CGGetOnlineDisplayList(16, ids, &count) != kCGErrorSuccess) return 0;
    int ext = 0;
    for (uint32_t i = 0; i < count; i++) {
        if (!CGDisplayIsBuiltin(ids[i])) ext++;
    }
    return ext;
}

static CGDirectDisplayID find_builtin_cg_display(int *is_active) {
    CGDirectDisplayID ids[16];
    uint32_t count = 0;
    if (CGGetOnlineDisplayList(16, ids, &count) != kCGErrorSuccess) return kCGNullDirectDisplay;
    for (uint32_t i = 0; i < count; i++) {
        if (CGDisplayIsBuiltin(ids[i])) {
            if (is_active) *is_active = CGDisplayIsActive(ids[i]) ? 1 : 0;
            return ids[i];
        }
    }
    return kCGNullDirectDisplay;
}

static io_service_t find_internal_display(void) {
    io_iterator_t iter = IO_OBJECT_NULL;
    if (IOServiceGetMatchingServices(kIOMainPortDefault, IOServiceMatching("AppleBacklightDisplay"), &iter) != KERN_SUCCESS)
        return IO_OBJECT_NULL;
    io_service_t svc = IOIteratorNext(iter);
    IOObjectRelease(iter);
    return svc;
}

static int read_int_param(io_service_t svc, CFStringRef key, SInt32 *out) {
    CFDictionaryRef params = (CFDictionaryRef)IORegistryEntryCreateCFProperty(svc, CFSTR(kIODisplayParametersKey), kCFAllocatorDefault, 0);
    if (!params) return 0;
    int ok = 0;
    CFDictionaryRef sub = (CFDictionaryRef)CFDictionaryGetValue(params, key);
    if (sub && CFGetTypeID(sub) == CFDictionaryGetTypeID()) {
        CFNumberRef val = (CFNumberRef)CFDictionaryGetValue(sub, CFSTR("value"));
        if (val && CFNumberGetValue(val, kCFNumberSInt32Type, out)) ok = 1;
    }
    CFRelease(params);
    return ok;
}

static kern_return_t set_param(io_service_t svc, CFStringRef key, SInt32 val) {
    CFMutableDictionaryRef dict = CFDictionaryCreateMutable(kCFAllocatorDefault, 1,
        &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    CFNumberRef num = CFNumberCreate(kCFAllocatorDefault, kCFNumberSInt32Type, &val);
    CFDictionarySetValue(dict, key, num);
    kern_return_t kr = IORegistryEntrySetCFProperties(svc, dict);
    CFRelease(num);
    CFRelease(dict);
    return kr;
}

static int set_cg_enabled(CGDirectDisplayID builtin, bool enabled) {
    CGSConfigureDisplayEnabledFn fn = (CGSConfigureDisplayEnabledFn)dlsym(RTLD_DEFAULT, "CGSConfigureDisplayEnabled");
    if (!fn) {
        void *cg = dlopen("/System/Library/Frameworks/CoreGraphics.framework/CoreGraphics", RTLD_LAZY);
        if (cg) fn = (CGSConfigureDisplayEnabledFn)dlsym(cg, "CGSConfigureDisplayEnabled");
    }
    if (!fn) {
        fprintf(stderr, "ERROR: CGSConfigureDisplayEnabled not found\n");
        return -1;
    }
    CGDisplayConfigRef cfg = NULL;
    CGError err = CGBeginDisplayConfiguration(&cfg);
    if (err != kCGErrorSuccess || !cfg) {
        fprintf(stderr, "ERROR: CGBeginDisplayConfiguration failed (%d)\n", (int)err);
        return (int)err;
    }
    err = fn(cfg, builtin, enabled);
    if (err != kCGErrorSuccess) {
        fprintf(stderr, "ERROR: CGSConfigureDisplayEnabled(%d) failed (%d)\n", (int)enabled, (int)err);
        CGCancelDisplayConfiguration(cfg);
        return (int)err;
    }
    // Session-scoped so a reboot always restores the built-in display safely.
    err = CGCompleteDisplayConfiguration(cfg, kCGConfigureForSession);
    if (err != kCGErrorSuccess) {
        fprintf(stderr, "ERROR: CGCompleteDisplayConfiguration failed (%d)\n", (int)err);
        return (int)err;
    }
    return 0;
}

int main(int argc, char **argv) {
    const char *cmd = (argc > 1) ? argv[1] : "status";
    int ext = count_external_displays();
    int active = -1;
    CGDirectDisplayID builtin = find_builtin_cg_display(&active);
    io_service_t svc = find_internal_display();

    if (strcmp(cmd, "status") == 0) {
        SInt32 br = -1, lin = -1, pwr = -1;
        if (svc) {
            read_int_param(svc, CFSTR(kIODisplayBrightnessKey), &br);
            read_int_param(svc, CFSTR(kIODisplayLinearBrightnessKey), &lin);
            read_int_param(svc, CFSTR(kIODisplayPowerStateKey), &pwr);
            IOObjectRelease(svc);
        }
        printf("external_displays=%d builtin_id=0x%x builtin_active=%d brightness=%d linear=%d power_state=%d\n",
               ext, (unsigned)builtin, active, (int)br, (int)lin, (int)pwr);
        return 0;
    }

    if (strcmp(cmd, "disconnect") == 0) {
        if (ext == 0) {
            fprintf(stderr, "REFUSED: No external display online.\n");
            if (svc) IOObjectRelease(svc);
            return 2;
        }
        if (builtin == kCGNullDirectDisplay) {
            fprintf(stderr, "ERROR: Built-in display not found.\n");
            if (svc) IOObjectRelease(svc);
            return 1;
        }
        if (svc) {
            (void)set_param(svc, CFSTR(kIODisplayPowerStateKey), kIODisplayPowerStateOff);
            IOObjectRelease(svc);
        }
        int rc = set_cg_enabled(builtin, false);
        printf("disconnect: ext=%d builtin_id=0x%x cg_rc=%d\n", ext, (unsigned)builtin, rc);
        return rc == 0 ? 0 : 1;
    }

    if (strcmp(cmd, "reconnect") == 0) {
        if (builtin == kCGNullDirectDisplay) {
            fprintf(stderr, "ERROR: Built-in display not found.\n");
            if (svc) IOObjectRelease(svc);
            return 1;
        }
        int rc = set_cg_enabled(builtin, true);
        if (svc) {
            (void)set_param(svc, CFSTR(kIODisplayPowerStateKey), kIODisplayPowerStateOn);
            IOObjectRelease(svc);
        }
        printf("reconnect: ext=%d builtin_id=0x%x cg_rc=%d\n", ext, (unsigned)builtin, rc);
        return rc == 0 ? 0 : 1;
    }

    if (strcmp(cmd, "off") == 0) {
        int force = (argc > 2 && strcmp(argv[2], "--force") == 0);
        if (ext == 0 && !force) {
            fprintf(stderr, "REFUSED: No external display online (pass --force to override)\n");
            if (svc) IOObjectRelease(svc);
            return 2;
        }
        kern_return_t kr1 = svc ? set_param(svc, CFSTR(kIODisplayPowerStateKey), kIODisplayPowerStateOff) : kIOReturnNotFound;
        if (svc) IOObjectRelease(svc);
        printf("off: ext=%d dsyp_kr=0x%x\n", ext, (unsigned)kr1);
        return kr1 == KERN_SUCCESS ? 0 : 1;
    }

    if (strcmp(cmd, "on") == 0) {
        kern_return_t kr1 = svc ? set_param(svc, CFSTR(kIODisplayPowerStateKey), kIODisplayPowerStateOn) : kIOReturnNotFound;
        if (svc && argc > 2) {
            SInt32 target = (SInt32)atoi(argv[2]);
            if (target < 655) target = 65535;
            (void)set_param(svc, CFSTR(kIODisplayLinearBrightnessKey), target);
        }
        if (svc) IOObjectRelease(svc);
        printf("on: ext=%d dsyp_kr=0x%x\n", ext, (unsigned)kr1);
        return kr1 == KERN_SUCCESS ? 0 : 1;
    }

    if (svc) IOObjectRelease(svc);
    fprintf(stderr, "Usage: %s [status|disconnect|reconnect|off [--force]|on [linear_0_65535]]\n", argv[0]);
    return 1;
}
