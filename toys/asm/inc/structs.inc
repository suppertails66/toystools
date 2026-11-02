;========================================
; structs
;========================================

  ;===========================================================
  ; NEW
  ;===========================================================

  ;=======================
  ; 
  ;=======================
  
  START_STRUCT "FontData"
    STRUCT_DW "pWidthTable"
    STRUCT_DW "pKerningIndex"
    STRUCT_DW "pKerningData"
    
    STRUCT_DH "texpage"
  END_STRUCT
  
  .macro make_FontData,label,pWidthTable,pKerningIndex,pKerningData,texpage
    label:
      .dw pWidthTable
      .dw pKerningIndex
      .dw pKerningData
      
      .dh texpage
    
    .align 4
  .endmacro

  ;===========================================================
  ; ORIGINAL
  ;===========================================================

  ;=======================
  ; 
  ;=======================
  
  START_STRUCT "TextPrintState"
    STRUCT_DW "pTextDecodingStruct" ; 00
    STRUCT_DW "src" ; 04
    STRUCT_DW "scriptBaseRenderPos" ; 08
    STRUCT_DW "scriptCurrentRenderEndPos" ; 0C
    STRUCT_DW "scriptId" ; 10
    
    STRUCT_DH "baseX" ; 14
    STRUCT_DH "baseY" ; 16
    STRUCT_DH "charW" ; 18
    STRUCT_DH "charH" ; 1A
    STRUCT_DH "unk_1C" ; 1C
    STRUCT_DH "unk_1E" ; 1E
    STRUCT_DH "unk_20" ; 20
    STRUCT_DH "unk_22" ; 22
    STRUCT_DH "delayCounter" ; 24
    STRUCT_DH "depthTableDst" ; 26
    STRUCT_DH "clut" ; 28
    STRUCT_DH "unk_2A" ; 2A
    STRUCT_DH "altClut" ; 2C
;     STRUCT_DH "unk_2E"
;     STRUCT_DH "unk_30"
;     STRUCT_DH "unk_32"
;     STRUCT_DH "unk_34"
;     STRUCT_DH "unk_36"
;     STRUCT_DH "unk_38"
;     STRUCT_DH "unk_3A"
;     STRUCT_DH "unk_3C"
;     STRUCT_DH "unk_3E"
;     STRUCT_DH "unk_40"
;     STRUCT_DH "unk_42"
;     STRUCT_DH "unk_44"
;     STRUCT_DH "unk_46"
;     STRUCT_DH "unk_48"
;     STRUCT_DH "unk_4A"
;     STRUCT_DH "unk_4C"
;     STRUCT_DH "unk_4E"
;     STRUCT_DH "unk_50"
;     STRUCT_DH "unk_52"
;     STRUCT_DH "unk_54"
;     STRUCT_DH "unk_56"
    
    STRUCT_SETPOS 0x58
    STRUCT_DW "flags" ; 58
    STRUCT_DW "unk_5C" ; 5C
    STRUCT_DW "pNextLink" ; 60
  END_STRUCT

  ;=======================
  ; 
  ;=======================
  
  START_STRUCT "TextDecodingStruct"
    STRUCT_SETPOS 0x04
    ; points to 4b header followed by series of 4b character position specifiers
    STRUCT_DW "pDecodingTable" ; 04
  END_STRUCT

  ;=======================
  ; 
  ;=======================
  
  START_STRUCT "InterRenderStruct"
    STRUCT_SETPOS 0x04
    STRUCT_DH "x" ; 04
    STRUCT_DH "y" ; 06
    STRUCT_DH "w" ; 08
    STRUCT_DH "h" ; 0A
    STRUCT_DH "unk_0C" ; 0C
    STRUCT_DH "unk_0E" ; 0E
    STRUCT_DH "unk_10" ; 10
    STRUCT_DH "unk_12" ; 12
    STRUCT_DH "depthTableDst" ; 14
    STRUCT_DH "clut" ; 16
    
    STRUCT_DW "pMasterRenderStruct" ; 18
    STRUCT_DW "pDepthTableBase" ; 1C
;     STRUCT_DW "pNextLinkTable" ; 20
    STRUCT_DW "pRenderDataDst" ; 20
    STRUCT_DW "cmdAndColor" ; 24
  END_STRUCT

  ;=======================
  ; 
  ;=======================
  
  START_STRUCT "MasterRenderStruct"
    STRUCT_DW "unk_00"
    STRUCT_DW "pDepthTableBase"
    STRUCT_DW "unk_08"
    STRUCT_DW "unk_0C"
;    STRUCT_DW "unk_10"
    STRUCT_DW "pRenderListHead"
  END_STRUCT

  ;=======================
  ; 
  ;=======================
  
  START_STRUCT "WindowState"
    STRUCT_SETPOS 0xA0
    STRUCT_DH "w" ; A0
    STRUCT_DH "h" ; A2
  END_STRUCT

  ;=======================
  ; 
  ;=======================
  
  ; total size = 0xD8
  START_STRUCT "CharState"
    STRUCT_SETPOS 0x00
    STRUCT_DW "charId" ; 00
    STRUCT_DW "stamina" ; 04
    
    STRUCT_SETPOS 0x0C
    STRUCT_DH "stat_perception" ; 0C
    STRUCT_DH "stat_0E" ; 0E
    STRUCT_DH "stat_reputation" ; 10
    STRUCT_DH "stat_12" ; 12
    STRUCT_DH "stat_14" ; 14
    STRUCT_DH "stat_machine" ; 16
    STRUCT_DH "stat_energy" ; 18
    STRUCT_DH "stat_gadget" ; 1A
    STRUCT_DH "stat_electric" ; 1C
    STRUCT_DH "stat_chemical" ; 1E
    STRUCT_DH "stat_design" ; 20
    
    STRUCT_SETPOS 0x38
    STRUCT_DB "heldItemList" ; 0x38; 0x80 bytes
    
    STRUCT_SETPOS 0xB8
    STRUCT_DH "equippedItem1" ; 0xB8
    STRUCT_DH "equippedItem2" ; 0xBA
  END_STRUCT
