/*
 * Intel ACPI Component Architecture
 * AML/ASL+ Disassembler version 20200925 (64-bit version)
 * Copyright (c) 2000 - 2020 Intel Corporation
 * 
 * Disassembling to symbolic ASL+ operators
 *
 * Disassembly of SSDT-S3.aml, Fri Dec 25 23:15:31 2026
 *
 * Original Table Header:
 *     Signature        "SSDT"
 *     Length           0x00000065 (101)
 *     Revision         0x02
 *     Checksum         0x26
 *     OEM ID           "LEGION"
 *     OEM Table ID     "S3Enable"
 *     OEM Revision     0x00000001 (1)
 *     Compiler ID      "INTL"
 *     Compiler Version 0x20200925 (538970405)
 */
DefinitionBlock ("", "SSDT", 2, "LEGION", "S3Enable", 0x00000001)
{
    External (CNSB, FieldUnitObj)
    External (DAS3, FieldUnitObj)

    If (_OSI ("Darwin"))
    {
        If (((CNSB != Zero) || (DAS3 != One)))
        {
            Name (\_S3, Package (0x04)  // _S3_: S3 System State
            {
                0x03, 
                0x03, 
                Zero, 
                Zero
            })
        }
    }
}

