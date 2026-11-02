;========================================
; game-related
;========================================

  button_up equ 0x1000
  button_left equ 0x8000
  button_right equ 0x2000
  button_down equ 0x4000
  button_start equ 0x0800
  button_select equ 0x0100
  button_square equ 0x0080
  button_cross equ 0x0040
  button_circle equ 0x0020
  button_triangle equ 0x0010
  button_r1 equ 0x0008
  button_l1 equ 0x0004
  button_r2 equ 0x0002
  button_l2 equ 0x0001
  
  toys_numOverworldAreas equ 76
  
  toys_origCharW equ 12
  toys_origCharH equ 16

;========================================
; defines
;========================================

  ;======
  ; heap
  ;======
  
  heapSizeReduction equ 0x8000
  
  heapSize equ (0x168000-heapSizeReduction)
  heapBaseAddr equ (0x801F8000-heapSize)

;========================================
; constants
;========================================
  
  ;=====
  ; basic
  ;=====
  
  ; stack-passed function params seem to start at sp+16
  baseWastedStack equ 16
  
  ;=====
  ; TextPrintState.flags
  ;=====
  
  ; ? set when terminator reached?
  TextPrintState_flags_endReached     equ 0x40000000
  ; set when [speed] op is used with a value other than 0xFFFF to override
  ; the default printing speed
  TextPrintState_flags_speedOverrideOn     equ 0x10000000
  ; apparently must be set or text rendering is skipped
  TextPrintState_flags_visible             equ 0x02000000
  ; NEW
;   TextPrintState_flags_printPos_inDteSeq             equ 0x00000001
;   TextPrintState_flags_printPos_inHighByteOfLiteral  equ 0x00000002
  TextPrintState_flags_renderEnd_inDteSeq              equ 0x00000001
  TextPrintState_flags_renderEnd_inSecondByteOfLiteral equ 0x00000002
  
  TextPrintState_allNewFlags equ (TextPrintState_flags_renderEnd_inDteSeq|TextPrintState_flags_renderEnd_inSecondByteOfLiteral)
  
;   .expfunc TextPrintState_allNewFlags(),(TextPrintState_flags_renderEnd_inDteSeq|TextPrintState_flags_renderEnd_inSecondByteOfLiteral)
  
  ;=====
  ; fonts
  ;=====
  
  fontIndex_std        equ 0
  fontIndex_stdNarrow  equ 1
  fontIndex_stdItalic  equ 2
  fontIndex_stdBold    equ 3
  
  ;=====
  ; text global
  ;=====
  
  globalTextYOffset equ (-2)

  ;======
  ; kerning
  ;======
  
;   charRangeStart equ 0x00
  charRangeStart equ 0x08

  kerningBaseOffset equ 0
  kerningIndex_noKerningMarker equ 0xFFFF
  kerningRepeatLoopOffset equ 2
  
  fontDefaultKerning_std equ 0
  fontDefaultKerning_stdNarrow equ 0
  fontDefaultKerning_stdItalic equ 0
  fontDefaultKerning_stdBold equ 0
  
  ;=====
  ; dte
  ;=====
  
  dteBaseId equ 0x80
  
  ;=====
  ; ops
  ;=====
  
  op_baseId equ 0xF000
  
  op_newline_cmdIndex equ 1
  op_clear_cmdIndex equ 2
  op_wait_cmdIndex equ 4
  
  op_fontSet_baseCmdIndex equ 9
  op_fontSet_endCmdIndex equ (op_fontSet_baseCmdIndex+4)
  
  ;=====
  ; digits
  ;=====
  
  digitBaseId equ 0x20
;   minusSignId equ 0x1D
  minusSignId equ 0x0D
  
  digitSpacing equ 7
  
  ;=====
  ; skipping
  ;=====
  
  ; skip buttons for "actions" and text are separate mostly to avoid
  ; accidentally zooming through request end messages when fast-forwarding
  ; on the overworld
  
  actionSkipButtons equ (button_cross|button_l2|button_r2)
  textSkipButtons equ (button_triangle|button_square)
  
;========================================
; sprite sheets
;========================================
  
  ;=====
  ; 30 (overworld 1)
  ;=====
  
;   spriteSheet30_machineryLabelId equ 0x7F
  spriteSheet30_machineryLabelId equ 196
  spriteSheet30_areaListReqMarker equ 197
  
;========================================
; old memory
;========================================
  
  ;=====
  ; gameplay
  ;=====
  
  toys_selectedAreaId equ 0x80077974
  toys_labReputation equ 0x80079108
  toys_reqListMemPtr equ 0x80079128
  
  ;=====
  ; controls
  ;=====
  
  buttonsPressed equ 0x8006A910
  buttonsTriggered equ 0x8006A914
  buttonsRepeated equ 0x8006A918
  
  buttonFuncAssignments_up equ 0x80074B98
  buttonFuncAssignments_down equ 0x80074B9A
  buttonFuncAssignments_left equ 0x80074B9C
  buttonFuncAssignments_right equ 0x80074B9E
  
  textAdvanceButtons equ 0x80074BC2
  
  ;=====
  ; printing
  ;=====
  
  textSpeedSetting equ 0x8007B2A8
  textOverrideSpeed equ 0x8007B2AA
