#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOCFPlugIn.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/usb/IOUSBLib.h>
#include <IOKit/usb/USBSpec.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t parse_u16(const char *s, int *ok) {
    char *end = NULL;
    unsigned long v = strtoul(s, &end, 0);
    if (!s[0] || !end || *end != '\0' || v > 0xFFFFUL) {
        *ok = 0;
        return 0;
    }
    *ok = 1;
    return (uint16_t)v;
}

static io_iterator_t match_usb_class(const char *cls, uint16_t vid, uint16_t pid, kern_return_t *out_kr) {
    CFMutableDictionaryRef dict = IOServiceMatching(cls);
    if (!dict) {
        *out_kr = kIOReturnNoMemory;
        return IO_OBJECT_NULL;
    }
    int vid_i = (int)vid;
    int pid_i = (int)pid;
    CFNumberRef vid_num = CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &vid_i);
    CFNumberRef pid_num = CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &pid_i);
    if (!vid_num || !pid_num) {
        if (vid_num) CFRelease(vid_num);
        if (pid_num) CFRelease(pid_num);
        CFRelease(dict);
        *out_kr = kIOReturnNoMemory;
        return IO_OBJECT_NULL;
    }
    CFDictionarySetValue(dict, CFSTR(kUSBVendorID), vid_num);
    CFDictionarySetValue(dict, CFSTR(kUSBProductID), pid_num);
    CFRelease(vid_num);
    CFRelease(pid_num);

    io_iterator_t iter = IO_OBJECT_NULL;
    *out_kr = IOServiceGetMatchingServices(kIOMainPortDefault, dict, &iter);
    return iter;
}

static int reset_single_device(io_service_t service, uint16_t vid, uint16_t pid) {
    IOCFPlugInInterface **plug = NULL;
    SInt32 score = 0;
    kern_return_t kr = IOCreatePlugInInterfaceForService(
        service,
        kIOUSBDeviceUserClientTypeID,
        kIOCFPlugInInterfaceID,
        &plug,
        &score
    );
    printf("IOCreatePlugInInterfaceForService(0x%04x:0x%04x): 0x%08x\n", vid, pid, (unsigned)kr);
    if (kr != KERN_SUCCESS || !plug) {
        return 1;
    }

    IOUSBDeviceInterface320 **dev320 = NULL;
    IOUSBDeviceInterface187 **dev187 = NULL;
    HRESULT hr = (*plug)->QueryInterface(
        plug,
        CFUUIDGetUUIDBytes(kIOUSBDeviceInterfaceID320),
        (LPVOID *)&dev320
    );
    if (hr == S_OK && dev320) {
        printf("QueryInterface(IOUSBDeviceInterface320): OK\n");
    } else {
        printf("QueryInterface(IOUSBDeviceInterface320): 0x%08lx, trying 187\n", (unsigned long)hr);
        hr = (*plug)->QueryInterface(
            plug,
            CFUUIDGetUUIDBytes(kIOUSBDeviceInterfaceID187),
            (LPVOID *)&dev187
        );
        printf("QueryInterface(IOUSBDeviceInterface187): 0x%08lx\n", (unsigned long)hr);
    }
    (*plug)->Release(plug);

    if (dev320) {
        kr = (*dev320)->USBDeviceOpenSeize(dev320);
        printf("USBDeviceOpenSeize: 0x%08x\n", (unsigned)kr);
        if (kr != kIOReturnSuccess) {
            kr = (*dev320)->USBDeviceOpen(dev320);
            printf("USBDeviceOpen (fallback): 0x%08x\n", (unsigned)kr);
        }
        if (kr != kIOReturnSuccess) {
            (*dev320)->Release(dev320);
            return 2;
        }

        kr = (*dev320)->USBDeviceReEnumerate(dev320, 0);
        printf("USBDeviceReEnumerate(0): 0x%08x\n", (unsigned)kr);
        if (kr == kIOReturnUnsupported || kr == kIOReturnNotReady) {
            kern_return_t rkr = (*dev320)->ResetDevice(dev320);
            printf("ResetDevice (fallback): 0x%08x\n", (unsigned)rkr);
            kr = rkr;
        }

        kern_return_t ckr = (*dev320)->USBDeviceClose(dev320);
        printf("USBDeviceClose: 0x%08x\n", (unsigned)ckr);
        (*dev320)->Release(dev320);
        return (kr == kIOReturnSuccess) ? 0 : 3;
    }

    if (dev187) {
        kr = (*dev187)->USBDeviceOpenSeize(dev187);
        printf("USBDeviceOpenSeize: 0x%08x\n", (unsigned)kr);
        if (kr != kIOReturnSuccess) {
            kr = (*dev187)->USBDeviceOpen(dev187);
            printf("USBDeviceOpen (fallback): 0x%08x\n", (unsigned)kr);
        }
        if (kr != kIOReturnSuccess) {
            (*dev187)->Release(dev187);
            return 2;
        }

        kr = (*dev187)->USBDeviceReEnumerate(dev187, 0);
        printf("USBDeviceReEnumerate(0): 0x%08x\n", (unsigned)kr);
        if (kr == kIOReturnUnsupported || kr == kIOReturnNotReady) {
            kern_return_t rkr = (*dev187)->ResetDevice(dev187);
            printf("ResetDevice (fallback): 0x%08x\n", (unsigned)rkr);
            kr = rkr;
        }

        kern_return_t ckr = (*dev187)->USBDeviceClose(dev187);
        printf("USBDeviceClose: 0x%08x\n", (unsigned)ckr);
        (*dev187)->Release(dev187);
        return (kr == kIOReturnSuccess) ? 0 : 3;
    }

    return 1;
}

int main(int argc, char **argv) {
    uint16_t vid = 0x8087;
    uint16_t pid = 0x0032;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--vid") == 0 && i + 1 < argc) {
            int ok = 0;
            vid = parse_u16(argv[++i], &ok);
            if (!ok) {
                fprintf(stderr, "Invalid --vid value\n");
                return 64;
            }
        } else if (strcmp(argv[i], "--pid") == 0 && i + 1 < argc) {
            int ok = 0;
            pid = parse_u16(argv[++i], &ok);
            if (!ok) {
                fprintf(stderr, "Invalid --pid value\n");
                return 64;
            }
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("Usage: %s [--vid 0xXXXX] [--pid 0xXXXX]\n", argv[0]);
            return 0;
        } else {
            fprintf(stderr, "Unknown argument: %s\n", argv[i]);
            return 64;
        }
    }

    const char *classes[2] = { "IOUSBHostDevice", "IOUSBDevice" };
    int matched = 0;
    int rc = 1;

    for (int c = 0; c < 2 && matched == 0; c++) {
        kern_return_t kr = KERN_FAILURE;
        io_iterator_t iter = match_usb_class(classes[c], vid, pid, &kr);
        printf("match(%s, 0x%04x:0x%04x): 0x%08x\n", classes[c], vid, pid, (unsigned)kr);
        if (kr != KERN_SUCCESS || iter == IO_OBJECT_NULL) {
            continue;
        }

        io_service_t svc;
        while ((svc = IOIteratorNext(iter)) != IO_OBJECT_NULL) {
            matched++;
            uint64_t reg_id = 0;
            IORegistryEntryGetRegistryEntryID(svc, &reg_id);
            printf("Found %s entry id=0x%llx\n", classes[c], (unsigned long long)reg_id);
            rc = reset_single_device(svc, vid, pid);
            IOObjectRelease(svc);
        }
        IOObjectRelease(iter);
    }

    if (matched == 0) {
        fprintf(stderr, "No matching USB device found for 0x%04x:0x%04x\n", vid, pid);
        return 4;
    }
    return rc;
}
