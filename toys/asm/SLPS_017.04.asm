
;========================================
; basic stuff
;========================================

; .relativeinclude on

.psx

.fixloaddelay

;=======================
; build settings
;=======================

  ; nonzero to show lab reputation and character reputation on status screen
  asm_debug_hiddenStatsDisplayOn equ 1

;=======================
; include auto-generated index files
;=======================

;========================================
; generic includes
;========================================

  .include "asm/generic/functions.inc"
  .include "asm/generic/macros.inc"

;========================================
; constants
;========================================

  .include "asm/inc/consts.inc"

;========================================
; functions
;========================================

  .include "asm/inc/funcs.inc"

;========================================
; old structs
;========================================
    
  .include "asm/inc/structs.inc"

;========================================
; function declarations
;========================================

  .include "asm/inc/fdecs.inc"

;========================================
; generated files
;========================================

  .include "asm/gen/area_name_lengths.inc"
  
  ; a0 = entry to insert after
  ; a1 = new entry
;  linkIntoDisplayList equ 0x8003FD50

;   printConsecutiveStrings equ 0x80120C7C
;   triggerXaPlayback equ 0x8012B094
;   stopStreamedSound equ 0x8012B4D4
;   redrawObj equ 0x8012C280
;   initHeap equ 0x8012DF7C
;   allocHeap equ 0x8012E1E8
;   freeHeap equ 0x8012E218
;   freeRenderSlotSet equ 0x8013E69C
;   loadingWait equ 0x80132914
;   printPopUpDialogue equ 0x80134FE8
;   getConfigSetting equ 0x80135578
;   hideObjAndNext equ 0x801356E4
;   getPressedButtons equ 0x80135CD8
;   getTriggeredButtons equ 0x80135D10
;   checkIfConfirmButtonTriggered equ 0x80135DE4
;   printTwoLineSysMessage equ 0x801370C4
;   doPostCharPrintWait equ 0x80139C38
;   printText equ 0x80139DA0
;   sendToVramViaDispSlot equ 0x8013AA00
;   findVramFreeSpaceForData equ 0x8013BF70
;   sendGrpToFreeVramArea equ 0x8013C5D8
;   setUpDispSlotParams equ 0x8013DAE8
;   setUpWindowPos equ 0x80180288
;   setUpWindowWidth equ 0x80180594
;   setUpWindowHeight equ 0x80180698
;   memcpy equ 0x8018AA4C
;   memset equ 0x8018AA80
;   
;   strcmp equ 0x8018AB98
;   strcpy equ 0x8018ABFC
;   StoreImage equ 0x8018DD30
;   waitForGpuQueue equ 0x8018DA6C
;   sectorNumToBcdMsf equ 0x8019655C
;   
;   waitFrame equ 0x80189454

;========================================
; old memory
;========================================

;   charDecodingTableArray equ 0x801B2A78
; 
;   rawButtonsPressed equ 0x801CD688
;   rawButtonsPressedLastFrame equ 0x801CD6CC
; 
;   ; nonzero if in multiplayer mode?
;   multiplayerFlag equ 0x801CC644
;   multiplayerFlag_gp equ 0x46C
;   ; id of controller currently receiving input in multiplayer:
;   ; 1 = player 1, 2 = player 2
;   ; (seems to just remain 1 for single player, as you'd expect)
;   multiplayerCurrentControllerId equ 0x801CC646
;   multiplayerCurrentControllerId_gp equ 0x46E
;   
;   currentDispSlot equ 0x801CCB58
;   currentDispSlot_gp equ 0x980
;   
;   baseXaPlaybackSector equ 0x801CD114
;   baseXaPlaybackSector_gp equ 0xF3C
;   
;   endXaPlaybackSector equ 0x801CD118
;   endXaPlaybackSector_gp equ 0xF40
;   
;   currentXaPlaybackSector equ 0x801CD11C
;   currentXaPlaybackSector_gp equ 0xF44
;   
;   printCbcFlag equ 0x801CD410
;   
;   optionCursor_gp equ 0xFC0
;   optionStereo_gp equ 0xFC2
;   optionVoice_gp equ 0xFC4
;   
;   currentMenuType equ 0x801CD248
;   currentMenuType_gp equ 0x1070
;   
;   dispSlotSpecArray equ 0x801D25B2
;   dispSlotVramDstArray equ 0x801F62D8

;========================================
; defines
;========================================

  ;======
  ; basic
  ;======
  
;   button_l2 equ 0x0001
;   button_r2 equ 0x0002
;   button_l1 equ 0x0004
;   button_r1 equ 0x0008
;   button_triangle equ 0x0010
;   button_circle equ 0x0020
;   button_x equ 0x0040
;   button_square equ 0x0080
;   button_select equ 0x0100
;   button_start equ 0x0800
;   button_up equ 0x1000
;   button_right equ 0x2000
;   button_down equ 0x4000
;   button_left equ 0x8000
;   
;   ; fast-forward button
;   ffButton equ button_r2

;   heapStart equ 0x80010000
;   
;   ; removal of the old font and character conversion tables
;   ; frees up large amounts of memory, so we can reduce the size
;   ; of the heap and have more static memory
;   ; (strictly speaking, we don't need to adjust this value,
;   ; but it should make any errors more immediately obvious)
;   ; YUNA3.FON, YUNA3.TBL
;   removedHeapFileSize equ 0x29E00+0x2E00
;   oldHeapSize equ 0xF8000
;   oldHeapEnd equ heapStart+oldHeapSize
;   heapSize equ oldHeapSize-removedHeapFileSize
;   heapEnd equ heapStart+heapSize
;   
;   newStaticMemBlockStart equ heapEnd
;   newStaticMemBlockEnd equ oldHeapEnd

  ;======
  ; 
  ;======
  
  

;========================================
; additional includes
;========================================
    
;   .include "asm/includes/video_common.inc"

;============================================================================
; SLPS_017.04
;============================================================================

;   newExeLoadAddr equ 0x80010000
;   newExeEndAddr equ 0x801FF800
  newExeLoadAddr equ 0x80010000
  newExeEndAddr equ (0x80090000+heapSizeReduction)
  
;   newCodeStartSection equ 0x801FF000
;   newCodeEndSection   equ 0x801FF800
  
;.open "out/asm/SLPS_017.04", 0x80110000-0x800
.open "out/asm/SLPS_017.04", newExeLoadAddr-0x800
; load address in exe header
.org newExeLoadAddr-0x800+0x18
  .word newExeLoadAddr
; size field in exe header
.org newExeLoadAddr-0x800+0x1C
  .word newExeEndAddr-newExeLoadAddr

  ;===============================================
  ; regions
  ;===============================================
  
  ; disused area at original base of heap
  .defineregion 0x80090000,heapSizeReduction,0x00

  ;===============================================
  ; DEBUG:
  ; enable debug mode
  ;===============================================
  
;   .if asm_debugOn
;     ; after hudson logo, write v0 (which is currently 1) to debug flag
;     ; instead of clearing it
;     .org 0x80118090
;     
;       ; ???
;       ; if on, starting a new game goes directly to the ending movie.
;       ; however, it's checked many more times throughout gameplay...
;       ; having it on during battle seems to just end up freezing the game, though
;       ; (missing debug data?)
;       sw $zero, 0x1268($gp)
;   ;    sw $v0, 0x1268($gp)
;       
;       ; enables "scenario select" debug menu when starting new game
;   ;    sw $zero, debugFlagGp($gp)
;       sw $v0, debugFlagGp($gp)
;       
;       ; ? never checked, but written several times?
;       sw $zero, 0x1248($gp)
;   ;    sw $v0, 0x1248($gp)
;   .endif

  ;===============================================
  ; reduce heap size
  ;===============================================

;   .org 0x801186F4
;     li.u $a1,heapSize
;     jal initHeap
;     li.l $a1,heapSize
  
  .org 0x8004E904
    jal doNewHeapInit
  
  .autoregion
    doNewHeapInit:
      li $a0,heapBaseAddr
      li.u $a1,heapSize
      j initHeap
      li.l $a1,heapSize
  .endautoregion

  ;=============================================================================
  ; font
  ;=============================================================================
  
  ; ugh, this is horrible.
  ; armips' macro substitution can't do any of the things we actually want,
  ; like concatenating text to form a label name,
  ; so we have to half-ass it like this.
  .macro makeFont,prefix,widthLabel,kerningIndexLabel,kerningDataLabel
    .align 4
    widthLabel:
      .incbin prefix + "width.bin"
    .align 4
    
    .align 4
    kerningIndexLabel:
      .incbin prefix + "kerning_index.bin"
    kerningDataLabel:
      .incbin prefix + "kerning_data.bin"
    .align 4
  .endmacro
    
  .autoregion
    fontDataTable:
      .dw fontData_std
      .dw fontData_stdNarrow
      .dw fontData_stdItalic
      .dw fontData_stdBold
    
    make_FontData fontData_std,font_std_width,font_std_kerningIndex,font_std_kerningData,0x1E
    make_FontData fontData_stdNarrow,font_stdNarrow_width,font_stdNarrow_kerningIndex,font_stdNarrow_kerningData,0x1D
    make_FontData fontData_stdItalic,font_stdItalic_width,font_stdItalic_kerningIndex,font_stdItalic_kerningData,0x1C
    make_FontData fontData_stdBold,font_stdBold_width,font_stdBold_kerningIndex,font_stdBold_kerningData,0x1B
    
    makeFont "out/font/std/",\
      font_std_width,\
      font_std_kerningIndex,\
      font_std_kerningData
    makeFont "out/font/std_narrow/",\
      font_stdNarrow_width,\
      font_stdNarrow_kerningIndex,\
      font_stdNarrow_kerningData
    makeFont "out/font/std_italic/",\
      font_stdItalic_width,\
      font_stdItalic_kerningIndex,\
      font_stdItalic_kerningData
    makeFont "out/font/std_bold/",\
      font_stdBold_width,\
      font_stdBold_kerningIndex,\
      font_stdBold_kerningData
  .endautoregion

  ;=============================================================================
  ; text encoding
  ;=============================================================================

  ;=============================
  ; dte table
  ;=============================
    
  .autoregion
    textDteTable:
      .incbin "out/script/script_dictionary_2b.bin"
    .align 4
  .endautoregion

  ;=============================================================================
  ; updateScriptPrintingPos modifications
  ;=============================================================================

  ;=============================
  ; 
  ;=============================
  
  .org 0x800671C4
    j updateScriptPrintingPos_handleLiteral
  
  .autoregion
    ; at entry:
    ; a0 = renderPos (offset into script data in halfwords)
    ; a1 = TextPrintState
    ; a2 = srcptr (pointer to source script data);
    ;      0x0000($a2) == current 16-bit codepoint
    ; a3 = "done" flag (if nonzero at end of loop, loop is broken)
    ; v1 = 16-bit codepoint area that was just read
    updateScriptPrintingPos_handleLiteral:
      ; make up work:
      ; if delay counter nonzero, and we've now encountered a literal,
      ; do nothing until delay counter expires
      lhu $v0,TextPrintState_delayCounter($a1)
      nop
      beq $v0,$zero,@@delayCounterNotSet
      addiu $v0,-1
      ; if delay counter nonzero, done
        j 0x8006733C
        sh $v0,TextPrintState_delayCounter($a1)
      @@delayCounterNotSet:
      
      ; check second-byte flag
      lw $t7,TextPrintState_flags($a1)
      li $t6,TextPrintState_flags_renderEnd_inSecondByteOfLiteral
      and $v0,$t6,$t7
      beq $v0,$zero,@@get8BitCodepoint_notHighByte
      nop
        srl $v1,8
      @@get8BitCodepoint_notHighByte:
      ; v1 = 8-bit codepoint
      andi $v1,0xFF
      ; if zero, this is a dummy byte inserted for alignment purposes.
      ; ignore.
      bne $v1,$zero,@@notDummy
      li $t6,TextPrintState_flags_renderEnd_inSecondByteOfLiteral
        xor $t7,$t6
        ; advance past this codepoint area and continue loop
        j 0x800672E8
        sw $t7,TextPrintState_flags($a1)
      @@notDummy:
      
      ; check for dte sequence
      bltu $v1,dteBaseId,@@notDte
      li $t6,TextPrintState_flags_renderEnd_inDteSeq
        xor $t7,$t6
        sw $t7,TextPrintState_flags($a1)
      @@notDte:
      
      ; check dte flag; do nothing if set (second half of sequence still
      ; needs to be handled)
      li $t6,TextPrintState_flags_renderEnd_inDteSeq
      and $v0,$t7,$t6
      bne $v0,$zero,@@advancePos_done
      ; flip second-byte flag
      li $t6,TextPrintState_flags_renderEnd_inSecondByteOfLiteral
        xor $t7,$t6
        sw $t7,TextPrintState_flags($a1)
        ; if second-byte flag is now clear, we advanced past the second
        ; byte and now need to advance src pointers
        and $v0,$t7,$t6
        bne $v0,$zero,@@advancePos_done
        nop
          ; srcptr
          addiu $a2,2
          ; renderPos
          addiu $a0,1
      @@advancePos_done:
      
      ; make up work
      ; (some jump targets now differ due to the src pointers being
      ; pre-advanced, so we have to recreate this logic)
      
;       lhu $v0,TextPrintState_delayCounter($a1)
;       nop
;       beq $v0,$zero,@@delayCounterNotSet
;       addiu $v0,-1
;       ; if delay counter nonzero, done
;         j 0x8006733C
;         sh $v0,TextPrintState_delayCounter($a1)
;       @@delayCounterNotSet:
      
      lw $v0,TextPrintState_flags($a1)
      nop
      ; check TextPrintState_flags_speedOverrideOn
      and $v0,$t5
      beq $v0,$zero,@@speedOverrideOff
      nop
        ; set delay counter to manually overridden speed value
        lhu $v0,0($t1)
        j 0x80067340
        sh $v0,TextPrintState_delayCounter($a1)
      @@speedOverrideOff:
        ; set delay counter to what is probably user's standard speed setting
        ; (e.g. 1)
        lhu $v0,textSpeedSetting
        nop
        
        ; double speed
        bne $v0,1,@@not1
        nop
          ; HACK: for a speed of 1, we actually need to print 2 characters
          ; per frame, which the original game isn't designed to do.
          ; we use the simple solution of alternating between 0 and 1
          ; every time we reach this code.
          la $t7,updateScriptPrintingPos_handleLiteral_doubleCharParity
          lbu $v0,0($t7)
          nop
          xori $v0,1
          j @@done
          sb $v0,0($t7)
        @@not1:
          ; halve value
          srl $v0,1
        @@done:
        
        j 0x80067340
        sh $v0,TextPrintState_delayCounter($a1)
      
      updateScriptPrintingPos_handleLiteral_doubleCharParity:
        .db 0x00
      .align 4
  .endautoregion

  ;=============================
  ; 
  ;=============================
  
  .org 0x8006720C
    j updateScriptPrintingPos_handleOp
    nop
    
  .autoregion
    updateScriptPrintingPos_handleOp:
      beq $v1,0xFFFF,@@done_normal
      nop
      bltu $v1,(op_baseId+op_fontSet_baseCmdIndex),@@done_normal
      nop
      
      ; if e.g. a font change op
      ; no params and skip
      j 0x800672E8
      nop
      
      @@done_normal:
      ; make up work
      bne $v1,$t0,@@noMatch
      slt $v0, $t0, $v1
        j 0x800672F4
        nop
      @@noMatch:
      j 0x80067214
      nop
  .endautoregion

  ;=============================================================================
  ; resetTextPrintState modifications
  ;=============================================================================

  ;=============================
  ; clear new flags
  ;=============================
    
  .org 0x80066EA8
    ; note that we can't use hi() and lo() here due to the sign extension
    ; adjustments those apply
    lui $v0, 0xBFFF&(((~TextPrintState_allNewFlags) & 0xFFFF0000)>>16)
    lw $v1, 0x0058($a0)
    ori $v0, $v0, 0xFFFF&((~TextPrintState_allNewFlags) & 0x0000FFFF)

  ;=============================================================================
  ; renderScriptCurrentCharacters modifications
  ;=============================================================================

  ;=============================
  ; 
  ;=============================
    
  .org 0x80067350
    j renderScriptCurrentCharacters_entry
    addiu $sp, $sp, 0xFFD0
  
  .autoregion
    renderScriptCurrentCharacters_entry:
      sw $ra,renderScriptCurrentCharacters_entry_ra
      jal INLINE_init_renderScriptCurrentCharacters_vars
      nop
      
      lw $ra,renderScriptCurrentCharacters_entry_ra
      
      j 0x80067358
      sw $s3, 0x001C($sp)
    
    renderScriptCurrentCharacters_entry_ra:
      .dw 0x00000000
    .align 4
    
    INLINE_init_renderScriptCurrentCharacters_vars:
      ; init variables
      sw $zero,renderScriptCurrentCharacters_flags
      sw $zero,renderScriptCurrentCharacters_lastInsertedRenderLink
      sw $zero,renderScriptCurrentCharacters_currentFontData
      sb $zero,renderScriptCurrentCharacters_currentFontId
      sb $zero,renderScriptCurrentCharacters_prevChar
      sb $zero,renderScriptCurrentCharacters_currentChar
      li $v0,0xFFFF
      sh $v0,renderScriptCurrentCharacters_currentTexpage
      
      jr $ra
      nop
      
    renderScriptCurrentCharacters_flags:
      .dw 0x00000000
    renderScriptCurrentCharacters_lastInsertedRenderLink:
      .dw 0x00000000
    renderScriptCurrentCharacters_currentFontData:
      .dw 0x00000000
    renderScriptCurrentCharacters_currentTexpage:
      .dh 0xFFFF
    renderScriptCurrentCharacters_prevChar:
      .db 0x00
    renderScriptCurrentCharacters_currentChar:
      .db 0x00
    renderScriptCurrentCharacters_currentFontId:
      .db 0x00
    .align 4
  .endautoregion

  ;=============================
  ; handle font set opcodes
  ;=============================
  
  .org 0x80067520
    j renderScriptCurrentCharacters_handleNewOpcodes
    nop
  
  .autoregion
    renderScriptCurrentCharacters_handleNewOpcodes:
      ; make up work: terminator check
      bne $v1, $s4, @@notTerminator
      nop
        j 0x8006764C
        nop
      @@notTerminator:
      
      ; offset input by 0xF000
      li $v0,-0xF000
      addu $v1,$v0
      ; if result < 9, handle as normal
      blt $v1,9,@@done_normal
      nop
      
      bge $v1,op_fontSet_endCmdIndex,@@notFontSet
      nop
        subiu $v1,op_fontSet_baseCmdIndex
        sb.u $v1,renderScriptCurrentCharacters_currentFontId
        j 0x80067624
        sb.l $v1,renderScriptCurrentCharacters_currentFontId
      @@notFontSet:
      
      ; no match in our extended range: give up
      @@done_noMatch:
;       j 0x80067638
      j 0x80067624
      nop
      
      @@done_normal:
      
      ; HACK: if a newline or clear command, reset relevant fields
      beq $v1,op_wait_cmdIndex,@@resetLine
      nop
      beq $v1,op_clear_cmdIndex,@@resetLine
      nop
      bne $v1,op_newline_cmdIndex,@@notNewline
      nop
      @@resetLine:
        sb $r0,renderScriptCurrentCharacters_prevChar
        sb $r0,renderScriptCurrentCharacters_currentChar
      @@notNewline:
      
      ; make up work
      j 0x8006753C
      sll $v0,$v1,2
      
  .endautoregion

  ;=============================
  ; offset y-pos
  ;=============================
  
  ;=====
  ; 
  ;=====
  
  .org 0x800673A8
    j renderScriptCurrentCharacters_offsetYPos
;     nop

  .autoregion
    renderScriptCurrentCharacters_offsetYPos:
      ; make up work
      lhu $v0,TextPrintState_baseY($s3)
      j 0x800673B0
      addiu $v0,globalTextYOffset
  .endautoregion
  
  ;=====
  ; 
  ;=====
  
  .org 0x800675A8
    j renderScriptCurrentCharacters_offsetYPos_posOp
;     lhu $v1, 0x0004($s1)

  .autoregion
    renderScriptCurrentCharacters_offsetYPos_posOp:
      ; make up work
      lhu $v0,TextPrintState_baseY($s3)
      j 0x800675B0
      addiu $v0,globalTextYOffset
  .endautoregion
  
  ;=====
  ; 
  ;=====
  
  .org 0x80067610
    j renderScriptCurrentCharacters_offsetYPos_clearOp

  .autoregion
    renderScriptCurrentCharacters_offsetYPos_clearOp:
      ; make up work
      lhu $v0,TextPrintState_baseY($s3)
      j 0x80067618
      addiu $v0,globalTextYOffset
  .endautoregion
  
  ;=============================
  ; 
  ;=============================
  
  .org 0x80067510
    j renderScriptCurrentCharacters_doNewLiteralPrint
  
  .autoregion
    ; at entry:
    ; a0 = s0 = InterRenderStruct, which has been set up for a call to
    ;   renderTexturedPoly4p under the original game's text handling semantics
    ; s1 = srcptr (pointer to source script data);
    ;      0x0000($s1) == current 16-bit codepoint
    ; s2 = renderPos (offset into script data in halfwords)
    ; s3 = TextPrintState
    renderScriptCurrentCharacters_doNewLiteralPrint:
      ;=====
      ; do 8-bit codepoint conversion:
      ; - if inHighByteOfLiteral flag set, take the high byte of the
      ;   16-bit input; otherwise, take the low
      ; - if the read byte is 0, immediately skip to byte-advance and
      ;   end-of-print check
      ; - if the read byte corresponds to a DTE sequence, flip inDteSeq
      ;   and handle appropriately
      ;=====
      
      ; a2 = our flags
      lw $a2,renderScriptCurrentCharacters_flags
      ; a0 = 16-bit codepoint area
      lhu $a0,0($s1)
      ; check second-byte flag
      li $v1,TextPrintState_flags_renderEnd_inSecondByteOfLiteral
      and $v0,$v1,$a2
      beq $v0,$zero,@@get8BitCodepoint_notHighByte
      nop
        srl $a0,8
      @@get8BitCodepoint_notHighByte:
      ; a0 = 8-bit codepoint
      andi $a0,0xFF
      ; if zero, this is a dummy byte inserted for alignment purposes.
      ; ignore.
      beq $a0,$zero,@@advancePos
      nop
      
      ; check for dte sequence
      bltu $a0,dteBaseId,@@notDte
      li $v1,TextPrintState_flags_renderEnd_inDteSeq
        ; get pointer to base pos for this character pair in table
        subiu $a0,dteBaseId
        sll $a0,$a0,1
        la $a1,textDteTable
        addu $a0,$a1
        
        ; check if in-dte-seq flag set and target second character of
        ; pair if so
        and $v0,$v1,$a2
        beq $v0,$zero,@@dte_targetingFirstByte
        xor $a2,$v1
          addiu $a0,1
        @@dte_targetingFirstByte:
        
        ; fetch actual char id to be displayed
        lbu $a0,0($a0)
        ; flip dte flag state and save updated flags
        sw $a2,renderScriptCurrentCharacters_flags
      @@notDte:
      
      ;=====
      ; do printing lookups
      ; - get current font's FontData
      ; - apply kerning
      ; - compute target texpage
      ; - get width
      ;=====
      
      sb $a0,renderScriptCurrentCharacters_currentChar
      
      ; get current FontData pointer
      lbu $a2,renderScriptCurrentCharacters_currentFontId
      la $a3,fontDataTable
      sll $a2,2
      addu $a2,$a3
      lw $a2,0($a2)
      lbu $a1,renderScriptCurrentCharacters_prevChar
      sw $a2,renderScriptCurrentCharacters_currentFontData
      ; no kerning if prev char is 00
      beq $a1,$zero,@@kerningDone
      ; get kerning
      lw $a3,FontData_pKerningData($a2)
        lw $a2,FontData_pKerningIndex($a2)
        jal getCharKerning
        nop
        
        ; add kerning to x-pos
        lhu $t0,InterRenderStruct_x($s0)
;         lbu $a1,renderScriptCurrentCharacters_currentChar
        nop
        addu $t0,$v0
        sh $t0,InterRenderStruct_x($s0)
      @@kerningDone:
      
      ; render
      addu $a0,$zero,$s0
      jal renderScriptChar
      nop
      
      ; offset x by printed character's width
      lw $a0,renderScriptCurrentCharacters_currentFontData
      lbu $a1,renderScriptCurrentCharacters_currentChar
      lw $a0,FontData_pWidthTable($a0)
      lhu $a2,InterRenderStruct_x($s0)
      subiu $a3,$a1,charRangeStart
      addu $a0,$a3
      lbu $a0,0($a0)
      
      ; update prev char
;       lbu $a0,renderScriptCurrentCharacters_currentChar
;       nop
      sb $a1,renderScriptCurrentCharacters_prevChar
      
      addu $a0,$a2
      sh $a0,InterRenderStruct_x($s0)
      
      ;=====
      ; advance position:
      ; - if inDteSeq set, do nothing
      ; - otherwise, flip inHighByteOfLiteral.
      ;   if it's now clear, increment src pointers.
      ;=====
      
      @@advancePos:
      ; a2 = our flags
      li $a3,renderScriptCurrentCharacters_flags
      lw $a2,0($a3)
      ; check dte flag; do nothing if set (second half of sequence still
      ; needs to be handled)
      li $v1,TextPrintState_flags_renderEnd_inDteSeq
      and $v0,$v1,$a2
      bne $v0,$zero,@@advancePos_done
      ; flip second-byte flag
      li $v1,TextPrintState_flags_renderEnd_inSecondByteOfLiteral
        xor $a2,$a2,$v1
        sw $a2,0($a3)
        ; if second-byte flag is now clear, we advanced past the second
        ; byte and now need to advance src pointers
        and $v0,$v1,$a2
        bne $v0,$zero,@@advancePos_done
        nop
          ; srcptr
          addiu $s1,2
          ; renderPos
          addiu $s2,1
      @@advancePos_done:
      
      ;=====
      ; check if end-of-print position reached:
      ; - we now have to check if we're in the middle of a multi-char
      ;   literal sequence.
      ;   - if renderPos != endPos, not done
      ;   - otherwise, both inHighByteOfLiteral and inDteSeq of TextPrintState
      ;     must match our current state
      ;=====
      
      ; not done if current pos != endpos
      lw $v0,TextPrintState_scriptCurrentRenderEndPos($s3)
      lw $a2,renderScriptCurrentCharacters_flags
    renderScriptCurrentCharacters_doNewLiteralPrint_endJumpTarget:
      bltu $s2,$v0,@@notDone
      lw $a3,TextPrintState_flags($s3)
      ; 16-bit position matches, so check if byte+dte positions match
        li $a1,(TextPrintState_flags_renderEnd_inSecondByteOfLiteral|TextPrintState_flags_renderEnd_inDteSeq)
        ; done if both second-byte and dte flags of our current state
        ; match those of the print state's endpoint
        and $v0,$a2,$a1
        and $v1,$a3,$a1
        bne $v0,$v1,@@notDone
        nop
          j 0x8006764C
          nop
      @@notDone:
      j 0x800674E0
      nop

    ;=============================
    ; 
    ;=============================
    
    ; a0 = InterRenderStruct
    ; variables of renderScriptCurrentCharacters must be set up
    renderScriptChar:
      ; a1 = dst for generated data
      lw $a1,InterRenderStruct_pRenderDataDst($a0)
      
      ;=====
      ; updated texpage if changed
      ;=====
      
      ; a2 = current font data pointer
      lw $a2,renderScriptCurrentCharacters_currentFontData
      ; a3 = current texpage
      lhu $a3,renderScriptCurrentCharacters_currentTexpage
      ; t0 = size of generated data
      ; base size is 3 for the generated 7E command
      li $t0,3
      
      ; t1 = target font's texpage
      lhu $t1,FontData_texpage($a2)
      nop
      ; if current texpage != target, must generate texpage command
      beq $a3,$t1,@@texpageMatch
      nop
        ; size += 2 (E1 + 00 commands)
        addiu $t0,2
        ; E1 = set texpage
        li $v0,0xE100
        sh $v0,6($a1)
        sh $t1,4($a1)
        ; 00 = nop
        sw $zero,8($a1)
        ; offset base position so next texture command goes to correct pos
        addiu $a1,8
        
        ; update current texpage
        sh $t1,renderScriptCurrentCharacters_currentTexpage
      @@texpageMatch:
      
      ;=====
      ; generate render command
      ;=====
      
      ; a2 = target character
      lbu $a2,renderScriptCurrentCharacters_currentChar
      
      ; copy dst x
      lhu $v0,InterRenderStruct_x($a0)
      ; command id (7E = 16x16 blended) + color.
      ; use color value specified in input (needed for screen fades),
      ; but mask off passed command byte and replace with hardcoded one.
;       lui $v1,0x7E00
;       li $v1,0x7E808080
      lw $v1,InterRenderStruct_cmdAndColor($a0)
      sh $v0,8($a1)
      li $v0,0x00FFFFFF
      and $v1,$v0
      lui $v0,0x7E00
      or $v1,$v0
      ; copy dst y
      lhu $v0,InterRenderStruct_y($a0)
      sw $v1,4($a1)
      sh $v0,10($a1)
      
      ; convert char id to src x+y pos:
      ; - x = lownyb * 16
      ; - y = highnyb
      ; a3 = srcy
      andi $a3,$a2,0xF0
      ; a2 = srcx
      andi $a2,0x0F
      sll $a2,4
      
      lhu $v0,InterRenderStruct_clut($a0)
      sb $a2,12($a1)
      sh $v0,14($a1)
      sb $a3,13($a1)
      
      ;=====
      ; link in new data
      ;=====
      
      ; if a previous command exists, link after that.
      ; otherwise, link at the head of the normal target position
      ; in the ordering table.
      ; the original game always links at the top position of the ordering table,
      ; resulting in front-to-back drawing order, which is not what we want;
      ; our characters may overlap, unlike the original game's, and the font is
      ; specifically drawn to look "correct" when the next character overlaps
      ; the previous.
      ; (this also matters since we're using separate texpage set commands
      ; instead of integrating them into the texture render command)
      
      li $a3,0x00FFFFFF
      lw $a2,renderScriptCurrentCharacters_lastInsertedRenderLink
      lw $a1,InterRenderStruct_pRenderDataDst($a0)
      beq $a2,$zero,@@defaultLink
      addu $t1,$t0,$zero
      @@linkAfterPrev:
        ; update last link to go to new entry
        
        ; v0 = previous link's next link field
        lw $v0,0($a2)
        lui $t2,0xFF00
        ; t3 = low 24 bits
        and $t3,$v0,$a3
        ; t2 = top byte only
        and $t2,$v0,$t2
        ; v1 = low 24 bits of pointer to new data
        and $v1,$a1,$a3
        ; OR onto last link
        or $t2,$v1
        ; save to last link
        sw $t2,0($a2)
        
        ; update new entry to go to last link's next link
        
        ; add size field
        sll $t1,24
        or $t3,$t1
        
        ; set current data as last inserted link
;         sw $a1,renderScriptCurrentCharacters_lastInsertedRenderLink
        
        j @@done
        sw $t3,0($a1)
      @@defaultLink:
        ; set current data as last inserted link
;         sw $a1,renderScriptCurrentCharacters_lastInsertedRenderLink
        
        ; look up depth table base
        lhu $v0,InterRenderStruct_depthTableDst($a0)
        lw $a2,InterRenderStruct_pDepthTableBase($a0)
        ; add target*2
        sll $v0,2
        addu $a2,$v0
        
        lw $v0,0($a2)
        ; add size field
        sll $t1,24
        or $v0,$t1
        
        ; set as our link
        sw $v0,0($a1)
        
        ; update base link in table to inserted data
        ; remove top byte of pointer (to zero size field)
        and $a3,$a1
        ; save
        sw $a3,0($a2)
      @@done:
      
      ; set current data as last inserted link
      sw $a1,renderScriptCurrentCharacters_lastInsertedRenderLink
      
      ; update render dstpos
;       addu $t1,$t0,$zero
;       sll $t1,2
;       addu $a1,$t1
      ; add size of size+link field to total size
      addiu $t0,1
      ; multiply to byte size and add to render dstaddr
      sll $t0,2
      addu $a1,$t0
      jr $ra
      sw $a1,InterRenderStruct_pRenderDataDst($a0)
      
;       STARTFUNC "renderScriptChar"
;       
;       
;       
;       ENDFUNC
      
  .endautoregion

  ;=============================
  ; correctly check for render
  ; end after handling an op
  ;=============================
  
  ; original game only does coarse renderPos check;
  ; we now have to check the byte parity and dte flags as well
  
  .org 0x80067640
;    j renderScriptCurrentCharacters_doEndCheckAfterOp
    j renderScriptCurrentCharacters_doNewLiteralPrint_endJumpTarget
    nop
    
;   .autoregion
;     renderScriptCurrentCharacters_doEndCheckAfterOp:
; ;       ; make up work
; ;       bltu $s2,$v0,@@notDone
; ;       nop
; ;       
; ;       ; 
; ;       
; ;       @@notDone:
; ;       ; continue loop
; ;       j 0x800674E0
; ;       nop
;       j renderScriptCurrentCharacters_doNewLiteralPrint_endJumpTarget
;       nop
;   .endautoregion

  ;=============================================================================
  ; kerning
  ;=============================================================================
  
  .autoregion

    ;==================================
    ; $a0 = current char
    ; $a1 = previous char
    ; $a2 = kerning index pointer
    ; $a3 = kerning data pointer
    ; 
    ; returns kerning offset to correctly
    ; position current char relative to
    ; previous
    ;==================================
    
    getCharKerning:
  ;        jr $ra
  ;        li $v0,0
  ;        subiu $sp,8
  ;        sw $ra,0($sp)
  ;        sw $s0,4($sp)
        
        ;=====
        ; convert inputs from codepoints to raw indices
        ;=====
        
        subiu $a0,charRangeStart
        ; HACK: except actually we need the raw codepoint here because that's
        ; what the kerning data generator uses, and i don't feel like
        ; rewriting it
;         subiu $a1,charRangeStart
        
        ;=====
        ; get kerning index/data pointers for target font
        ;=====
        
  ;       ; a2 = index pointer
  ;       lw $t0,currentFontIndex
  ;       la $a2,fontKerningIndexTable
  ;       sll $t0,2
  ;       addu $a2,$t0
  ;       lw $a2,0($a2)
  ;       
  ;       ; a3 = data pointer
  ;       la $a3,fontKerningDataTable
  ;       addu $a3,$t0
  ;       lw $a3,0($a3)
        
        ;=====
        ; first, check if either current or previous character
        ; has a no-kerning marker (0xFFFF) in the index.
        ; if so, always use null kerning.
        ;=====
        
        ; prev char
;         sll $v0,$a1,1
;         addu $v1,$a2,$v0
;         lhu $v0,0($v1)
;         ; a3 = fontKerningData
;   ;        la.u $a3,fontKerningData
;         nop
;         beq $v0,kerningIndex_noKerningMarker,@@done
;         li $v0,0
        
        ; next char
        sll $v0,$a0,1
        addu $v1,$a2,$v0
        lhu $v1,0($v1)
  ;        la.l $a3,fontKerningData
        nop
        beq $v1,kerningIndex_noKerningMarker,@@done
        li $v0,0
        
        ;=====
        ; look up kerning
        ;=====
        
        ; a3 = pointer to data start
  ;          la $a3,fontKerningData
        addu $a3,$v1
        ; a2 = current kerning value (initially -1)
        li $a2,-1
  ;        la $a2,fontDefaultKerningTable
  ;        addu $a2,$t0
  ;        lw $a2,0($a2)
  ;        nop
  ;        addiu $a2,-1
        
        @@checkLoop:
          ; v0 = next byte
          lbu $v0,0($a3)
          nop
          ; v1 = high nybble
          andi $v1,$v0,0xF0
          
          ; 0xF0 = terminator
          bne $v0,0xF0,@@notTerminator
          nop
            ; assume null kerning
            j @@done
            li $v0,0
          @@notTerminator:
          
          ; 0xF1-0xFF = kerning value change
          bne $v1,0xF0,@@notIncrement
          ; t0 = low nybble
          andi $t0,$v0,0x0F
            ; kerning += signed value
            lb $v0,0($a3)
            ; ++src
            addiu $a3,1
            j @@checkLoop
            addu $a2,$v0
          @@notIncrement:
          
          ; 0xE0-0xEF = repeat
          bne $v1,0xE0,@@notRepeat
          nop
            ; t1 = base value for repeat
            lbu $t1,1($a3)
            ; src += 2
            addiu $a3,2
            
            ; v1 = max value of check
            addu $v1,$t0,$t1
            addiu $v1,kerningRepeatLoopOffset
            
            blt $a1,$t1,@@checkLoop
            nop
            ble $a1,$v1,@@matched
            nop
            j @@checkLoop
            nop
          @@notRepeat:
          
          ; literal
          ; if ID of previous character, return current kerning
          bne $v0,$a1,@@checkLoop
          ; ++src
          addiu $a3,1
          
        @@matched:
        ; return current kerning
        move $v0,$a2
        
      @@done:
      ; offset result by global kerning
      jr $ra
      addiu $v0,kerningBaseOffset
  ;     lw $a0,currentFontIndex
  ;     la $a1,fontDefaultKerningTable
  ;     sll $a0,2
  ;     addu $a0,$a1
  ;     lw $a0,0($a0)
  ;     nop
  ;     jr $ra
  ;     addu $v0,$a0
      
  .endautoregion

  ;=============================================================================
  ; number printing
  ;=============================================================================
  
  ;=============================
  ; digit
  ;=============================
  
  .org 0x80067840
    j renderNum_printNextDigit
    nop
  
  .autoregion
    renderNum_printNextDigit:
      ; init for call to renderScriptChar as though starting new string
      jal INLINE_init_renderScriptCurrentCharacters_vars
      addiu $a1,(digitBaseId)
      
      ; set target char
      sb $a1,renderScriptCurrentCharacters_currentChar
      ; set target font data
      la $v0,fontData_std
      sw $v0,renderScriptCurrentCharacters_currentFontData
      
      jal renderScriptChar
      nop
      
      ; offset x-pos by width
      lhu $v0,4($s0)
      nop
      subiu $v0,digitSpacing
;       sh $v0,4($s0)
      
      ; make up work
      lw $a0, 0x002C($s0)
      j 0x80067870
      mult $a0, $s1
    .endautoregion
  
  ;=============================
  ; negative sign
  ;=============================
  
  .org 0x800678A0
    j renderNum_printNegativeSign
    addu $a0, $s0, $zero
  
  .autoregion
    renderNum_printNegativeSign:
      ; init for call to renderScriptChar as though starting new string
      jal INLINE_init_renderScriptCurrentCharacters_vars
      nop
      li $a1,(minusSignId)
      
      ; set target char
      sb $a1,renderScriptCurrentCharacters_currentChar
      ; set target font data
      la $v0,fontData_std
      sw $v0,renderScriptCurrentCharacters_currentFontData
      
      ; offset x-pos so minus sign is at correct position
;       lh $v0,InterRenderStruct_x($a0)
;       nop
;       addiu $v0,-3
;       sh $v0,InterRenderStruct_x($a0)
      
      jal renderScriptChar
      nop
      
      j 0x800678A8
      nop
  .endautoregion

  ;=============================
  ; offset y-pos
  ;=============================
  
  .org 0x8006772C
    j renderNum_offsetYPos
  
  .autoregion
    renderNum_offsetYPos:
      ; make up work
      lhu $v0,6($a3)
      j 0x80067734
      addiu $v0,globalTextYOffset
  .endautoregion

  ;=============================================================================
  ; printNumToWindow modifications
  ;=============================================================================

  ;=============================
  ; offset x-pos to match
  ; original right alignment
  ;=============================
  
  ; original game specifies target position as where the final digit
  ; of the number should go, specified in terms of 12px-width character
  ; cells. since our numbers are narrower, we need to apply an extra
  ; offset to the computed pixel position so that the right side of the
  ; number we generate matches the original positioning.
  
  .org 0x8001CA88
    j printNumToWindow_offsetXPos
  
  .autoregion
    printNumToWindow_offsetXPos:
      ; make up work
      lw $v1, 0x0018($sp)
      j 0x8001CA90
      addiu $v1,(toys_origCharW-digitSpacing)
  .endautoregion
  
  ;=============================================================================
  ; yes/no prompt
  ;=============================================================================
  
  yesNoPrompt_yes_leftOffset equ 37
  yesNoPrompt_yes_width equ 19
  yesNoPrompt_no_leftOffset equ 90
  yesNoPrompt_no_width equ 16

  ;=============================
  ; size/pos for "yes" option
  ;=============================
  
  ; original game peculiarly calculates the highlight size and position
  ; "dynamically" based on a passed-in character width, even though it's
  ; always 12 (perhaps the programmer was playing it safe in case the
  ; font spacing was changed later).
  ; we don't need to bother and can just use hardcoded values.
  
  .org 0x8001D9D4
;     j yesNoPrompt_pos_yes
;     nop
  .area 0x8001D9F8-.
    ; v1 = x-pos for "yes" in prompt text
    lh $v1,0x14($s3)
    ; v0 = width of highlight
    li $v0,yesNoPrompt_yes_width
    addiu $v1,yesNoPrompt_yes_leftOffset
    sw.u $v1,0x1F800050
    j 0x8001DA24
    sw.l $v1,0x1F800050
  .endarea
  
;   .autoregion
;     yesNoPrompt_pos_yes:
;       
;       
;       j 0x8001DA24
;       nop
;   .endautoregion

  ;=============================
  ; size/pos for "no" option
  ;=============================
  
  .org 0x8001D9F8
  .area 0x8001DA24-.
    ; v1 = x-pos for "no" in prompt text
    lh $v1,0x14($s3)
    ; v0 = width of highlight
    li $v0,yesNoPrompt_no_width
    addiu $v1,yesNoPrompt_no_leftOffset
    sw.u $v1,0x1F800050
    j 0x8001DA24
    sw.l $v1,0x1F800050
  .endarea
  
  ;=============================================================================
  ; item create menu
  ;=============================================================================
  
  itemCreateMenu_nonWindowNumXOffset equ (-2)
  itemCreateMenu_nonWindowNumYOffset equ ((-globalTextYOffset)-1)

  ;=============================
  ; quantity to make
  ;=============================

  ;=====
  ; offset x-pos
  ;=====
  
  .org 0x8001C23C
    addiu $v0, $v0, 0x00A6+(itemCreateMenu_nonWindowNumXOffset)

  ;=====
  ; offset y-pos
  ;=====
  
  .org 0x8001C25C
    addiu $v0, $v0, 0x007A+(itemCreateMenu_nonWindowNumYOffset)

  ;=============================
  ; days required
  ;=============================

  ;=====
  ; offset x-pos
  ;=====
  
  .org 0x8001C314
    addiu $v0, $v0, 0x00A6+(itemCreateMenu_nonWindowNumXOffset)

  ;=====
  ; offset y-pos
  ;=====
  
  .org 0x8001C334
    addiu $v0, $v0, 0x007A+(itemCreateMenu_nonWindowNumYOffset)
  
  ;=============================================================================
  ; area name label
  ;=============================================================================

;   areaNameLabel_windowHeight equ 0x10
  ; increased to accommodate taller font
  areaNameLabel_windowHeight equ 0x14
  
  ;=============================
  ; hardcoded height
  ;=============================
  
  .org 0x8001A870
    ori $v0, $zero, areaNameLabel_windowHeight
  
  ;=============================
  ; new widths
  ;=============================
  
  .macro outputAreaNameLength,name
    .dh ((name+11)/12)
  .endmacro
  
  .org 0x80068638
  .area (toys_numOverworldAreas*2)
    ; gee i sure wish armips had looping constructs.
    ; and no, you can't even do this with a recursive macro because macro
    ; parameters can't be inserted into identifier names.
    outputAreaNameLength(areaNameLength_0)
    outputAreaNameLength(areaNameLength_1)
    outputAreaNameLength(areaNameLength_2)
    outputAreaNameLength(areaNameLength_3)
    outputAreaNameLength(areaNameLength_4)
    outputAreaNameLength(areaNameLength_5)
    outputAreaNameLength(areaNameLength_6)
    outputAreaNameLength(areaNameLength_7)
    outputAreaNameLength(areaNameLength_8)
    outputAreaNameLength(areaNameLength_9)
    outputAreaNameLength(areaNameLength_10)
    outputAreaNameLength(areaNameLength_11)
    outputAreaNameLength(areaNameLength_12)
    outputAreaNameLength(areaNameLength_13)
    outputAreaNameLength(areaNameLength_14)
    outputAreaNameLength(areaNameLength_15)
    outputAreaNameLength(areaNameLength_16)
    outputAreaNameLength(areaNameLength_17)
    outputAreaNameLength(areaNameLength_18)
    outputAreaNameLength(areaNameLength_19)
    outputAreaNameLength(areaNameLength_20)
    outputAreaNameLength(areaNameLength_21)
    outputAreaNameLength(areaNameLength_22)
    outputAreaNameLength(areaNameLength_23)
    outputAreaNameLength(areaNameLength_24)
    outputAreaNameLength(areaNameLength_25)
    outputAreaNameLength(areaNameLength_26)
    outputAreaNameLength(areaNameLength_27)
    outputAreaNameLength(areaNameLength_28)
    outputAreaNameLength(areaNameLength_29)
    outputAreaNameLength(areaNameLength_30)
    outputAreaNameLength(areaNameLength_31)
    outputAreaNameLength(areaNameLength_32)
    outputAreaNameLength(areaNameLength_33)
    outputAreaNameLength(areaNameLength_34)
    outputAreaNameLength(areaNameLength_35)
    outputAreaNameLength(areaNameLength_36)
    outputAreaNameLength(areaNameLength_37)
    outputAreaNameLength(areaNameLength_38)
    outputAreaNameLength(areaNameLength_39)
    outputAreaNameLength(areaNameLength_40)
    outputAreaNameLength(areaNameLength_41)
    outputAreaNameLength(areaNameLength_42)
    outputAreaNameLength(areaNameLength_43)
    outputAreaNameLength(areaNameLength_44)
    outputAreaNameLength(areaNameLength_45)
    outputAreaNameLength(areaNameLength_46)
    outputAreaNameLength(areaNameLength_47)
    outputAreaNameLength(areaNameLength_48)
    outputAreaNameLength(areaNameLength_49)
    outputAreaNameLength(areaNameLength_50)
    outputAreaNameLength(areaNameLength_51)
    outputAreaNameLength(areaNameLength_52)
    outputAreaNameLength(areaNameLength_53)
    outputAreaNameLength(areaNameLength_54)
    outputAreaNameLength(areaNameLength_55)
    outputAreaNameLength(areaNameLength_56)
    outputAreaNameLength(areaNameLength_57)
    outputAreaNameLength(areaNameLength_58)
    outputAreaNameLength(areaNameLength_59)
    outputAreaNameLength(areaNameLength_60)
    outputAreaNameLength(areaNameLength_61)
    outputAreaNameLength(areaNameLength_62)
    outputAreaNameLength(areaNameLength_63)
    outputAreaNameLength(areaNameLength_64)
    outputAreaNameLength(areaNameLength_65)
    outputAreaNameLength(areaNameLength_66)
    outputAreaNameLength(areaNameLength_67)
    outputAreaNameLength(areaNameLength_68)
    outputAreaNameLength(areaNameLength_69)
    outputAreaNameLength(areaNameLength_70)
    outputAreaNameLength(areaNameLength_71)
    outputAreaNameLength(areaNameLength_72)
    outputAreaNameLength(areaNameLength_73)
    outputAreaNameLength(areaNameLength_74)
    outputAreaNameLength(areaNameLength_75)
    .align 4
  .endarea
  
  ;=============================
  ; nudge table
  ;=============================
  
  .macro outputAreaNameNudge,name
    .if ((name%12) == 0)
      .db 0x00+1
    .else
      .db ((12-(name%12))/2)+1
    .endif
  .endmacro
  
  .autoregion
    areaNameLength_xNudgeTable:
      outputAreaNameNudge(areaNameLength_0)
      outputAreaNameNudge(areaNameLength_1)
      outputAreaNameNudge(areaNameLength_2)
      outputAreaNameNudge(areaNameLength_3)
      outputAreaNameNudge(areaNameLength_4)
      outputAreaNameNudge(areaNameLength_5)
      outputAreaNameNudge(areaNameLength_6)
      outputAreaNameNudge(areaNameLength_7)
      outputAreaNameNudge(areaNameLength_8)
      outputAreaNameNudge(areaNameLength_9)
      outputAreaNameNudge(areaNameLength_10)
      outputAreaNameNudge(areaNameLength_11)
      outputAreaNameNudge(areaNameLength_12)
      outputAreaNameNudge(areaNameLength_13)
      outputAreaNameNudge(areaNameLength_14)
      outputAreaNameNudge(areaNameLength_15)
      outputAreaNameNudge(areaNameLength_16)
      outputAreaNameNudge(areaNameLength_17)
      outputAreaNameNudge(areaNameLength_18)
      outputAreaNameNudge(areaNameLength_19)
      outputAreaNameNudge(areaNameLength_20)
      outputAreaNameNudge(areaNameLength_21)
      outputAreaNameNudge(areaNameLength_22)
      outputAreaNameNudge(areaNameLength_23)
      outputAreaNameNudge(areaNameLength_24)
      outputAreaNameNudge(areaNameLength_25)
      outputAreaNameNudge(areaNameLength_26)
      outputAreaNameNudge(areaNameLength_27)
      outputAreaNameNudge(areaNameLength_28)
      outputAreaNameNudge(areaNameLength_29)
      outputAreaNameNudge(areaNameLength_30)
      outputAreaNameNudge(areaNameLength_31)
      outputAreaNameNudge(areaNameLength_32)
      outputAreaNameNudge(areaNameLength_33)
      outputAreaNameNudge(areaNameLength_34)
      outputAreaNameNudge(areaNameLength_35)
      outputAreaNameNudge(areaNameLength_36)
      outputAreaNameNudge(areaNameLength_37)
      outputAreaNameNudge(areaNameLength_38)
      outputAreaNameNudge(areaNameLength_39)
      outputAreaNameNudge(areaNameLength_40)
      outputAreaNameNudge(areaNameLength_41)
      outputAreaNameNudge(areaNameLength_42)
      outputAreaNameNudge(areaNameLength_43)
      outputAreaNameNudge(areaNameLength_44)
      outputAreaNameNudge(areaNameLength_45)
      outputAreaNameNudge(areaNameLength_46)
      outputAreaNameNudge(areaNameLength_47)
      outputAreaNameNudge(areaNameLength_48)
      outputAreaNameNudge(areaNameLength_49)
      outputAreaNameNudge(areaNameLength_50)
      outputAreaNameNudge(areaNameLength_51)
      outputAreaNameNudge(areaNameLength_52)
      outputAreaNameNudge(areaNameLength_53)
      outputAreaNameNudge(areaNameLength_54)
      outputAreaNameNudge(areaNameLength_55)
      outputAreaNameNudge(areaNameLength_56)
      outputAreaNameNudge(areaNameLength_57)
      outputAreaNameNudge(areaNameLength_58)
      outputAreaNameNudge(areaNameLength_59)
      outputAreaNameNudge(areaNameLength_60)
      outputAreaNameNudge(areaNameLength_61)
      outputAreaNameNudge(areaNameLength_62)
      outputAreaNameNudge(areaNameLength_63)
      outputAreaNameNudge(areaNameLength_64)
      outputAreaNameNudge(areaNameLength_65)
      outputAreaNameNudge(areaNameLength_66)
      outputAreaNameNudge(areaNameLength_67)
      outputAreaNameNudge(areaNameLength_68)
      outputAreaNameNudge(areaNameLength_69)
      outputAreaNameNudge(areaNameLength_70)
      outputAreaNameNudge(areaNameLength_71)
      outputAreaNameNudge(areaNameLength_72)
      outputAreaNameNudge(areaNameLength_73)
      outputAreaNameNudge(areaNameLength_74)
      outputAreaNameNudge(areaNameLength_75)
    .align 4
  .endautoregion
  
  ;=============================
  ; use nudge table
  ;=============================
  
  .org 0x8001ABC0
    j areaLabel_useNudgeTable
    nop
  
  .autoregion
    areaLabel_useNudgeTable:
      ; NOTE: a0-a1, v0 currently in use
      
      ; v1 = target location index
      lhu $v1,0x80077974
;       la $t0,areaNameLength_xNudgeTable
      lui $t0,hi(areaNameLength_xNudgeTable)
      addu $v1,$t0
;       lbu $v1,0($v1)
      lb $v1,lo(areaNameLength_xNudgeTable)($v1)
      nop
      addu $a1,$v1
      
      ; make up work (probably-useless cast)
      sll $a1, $a1, 16
      j 0x8001ABC8
      sra $a1, $a1, 16
  .endautoregion

  ;=============================
  ; offset y-pos
  ;=============================
  
;   .if (globalTextYOffset != 0)
    .org 0x8001ABC8
      ; we actually want this NOT to be offset, so add the inverse.
      ; also add an extra offset of 1.
      addiu $a2,2+(-globalTextYOffset)+1
;   .endif
  
  ;=============================================================================
  ; cursor highlight
  ;=============================================================================
  
  cursorHighlight_globalYOffset equ ((globalTextYOffset)-3)
  cursorHighlight_globalHOffset equ 5

  ;=============================
  ; standard
  ;=============================
  
  ;=====
  ; y
  ;=====
  
  .org 0x8001D8A4
    addiu $v0, $s4, 0x0003+(cursorHighlight_globalYOffset)
  
  ;=====
  ; h
  ;=====
  
  .org 0x8001D8B8
    ori $v0, $zero, 0x000A+(cursorHighlight_globalHOffset)

  ;=============================
  ; yes/no
  ;=============================
  
  ;=====
  ; y
  ;=====
  
  .org 0x8001DA54
    addiu $v1, $v1, 0x0003+(cursorHighlight_globalYOffset)
  
  ;=====
  ; h
  ;=====
  
  .org 0x8001DA38
    ori $v0, $zero, 0x000A+(cursorHighlight_globalHOffset)
  
;   cursorHighlight_globalOffset_upper equ ((globalTextYOffset)-1)
; ;   cursorHighlight_globalOffset_lower equ cursorHighlight_globalOffset_upper
;   cursorHighlight_globalOffset_lower equ 0
; 
;   ;=============================
;   ; offset y-pos UL
;   ;=============================
;   
;   .org 0x8001D520
;     j cursorHighlight_offsetYPosUL
;   
;   .autoregion
;     cursorHighlight_offsetYPosUL:
;       ; make up work
;       lw $v0, 0x0054($a1)
;       nop
;       j 0x8001D528
;       addiu $v0,cursorHighlight_globalOffset_upper
;   .endautoregion
; 
;   ;=============================
;   ; offset y-pos UR
;   ;=============================
;   
;   .org 0x8001D540
;     j cursorHighlight_offsetYPosUR
;   
;   .autoregion
;     cursorHighlight_offsetYPosUR:
;       ; make up work
;       lw $v0, 0x0054($a1)
;       nop
;       j 0x8001D548
;       addiu $v0,cursorHighlight_globalOffset_upper
;   .endautoregion
; 
;   ;=============================
;   ; offset y-pos LL
;   ;=============================
;   
;   .org 0x8001D558
;     j cursorHighlight_offsetYPosLL
;   
;   .autoregion
;     cursorHighlight_offsetYPosLL:
;       ; make up work
;       lw $v0, 0x0054($a1)
;       nop
;       j 0x8001D564
;       addiu $v0,cursorHighlight_globalOffset_lower
;   .endautoregion
; 
;   ;=============================
;   ; offset y-pos LR
;   ;=============================
;   
;   .org 0x8001D580
;     j cursorHighlight_offsetYPosLR
;   
;   .autoregion
;     cursorHighlight_offsetYPosLR:
;       ; make up work
;       lw $v0, 0x0054($a1)
;       nop
;       j 0x8001D58C
;       addiu $v0,cursorHighlight_globalOffset_lower
;   .endautoregion
  
  ;=============================================================================
  ; adjust "ko" quantity marker where needed
  ;=============================================================================
  
  ; note that we need to accommodate up to a 3-digit quantity
  
  ; in character cells (12px)
;   statusScreen_numberRightCellOffset equ 1
  statusScreen_quantityPos equ 2
  ; in pixels
;   statusScreen_quantityMarkerLeftOffset equ (-14)
  statusScreen_quantityMarkerLeftOffset equ (-21)
  
  ;=============================
  ; status screen, gathering items
  ;=============================
  
  ;=====
  ; offset number position rightward
  ;=====
  
  .org 0x8003273C
    j statusScreen_itemTakeQuantity_pos
  
  .autoregion
    statusScreen_itemTakeQuantity_pos:
      ; make up work: almost certainly unnecessary cast
      sll $v0,16
      sra $a1,$v0,16
      
      j 0x80032748
;       addiu $a1,statusScreen_numberRightCellOffset
      li $a1,statusScreen_quantityPos
  .endautoregion
  
  ;=====
  ; offset new "x" quantity indicator so it's left of the number
  ;=====
  
  .org 0x8003279C
;     addiu $a1,0xC
    addiu $a1,statusScreen_quantityMarkerLeftOffset
  
  ;=============================
  ; status screen, item creation
  ;=============================
  
  ;=====
  ; offset number position rightward
  ;=====
  
  .org 0x800327CC
    j statusScreen_itemCreateQuantity_pos
  
  .autoregion
    statusScreen_itemCreateQuantity_pos:
      ; make up work: almost certainly unnecessary cast
      sll $v0,16
      sra $a1,$v0,16
      
      j 0x800327D8
;       addiu $a1,statusScreen_numberRightCellOffset
      li $a1,statusScreen_quantityPos
  .endautoregion
  
  ;=====
  ; offset new "x" quantity indicator so it's left of the number
  ;=====
  
  .org 0x8003280C
;     addiu $a1,0xC
    addiu $a1,statusScreen_quantityMarkerLeftOffset
  
  ;=============================
  ; request materials given message
  ;=============================
  
  ;=====
  ; offset "x" quantity indicator
  ;=====
  
  .org 0x80037908
    ori $a3, $zero, 0x0090+(-28)
  
  ;=============================
  ; shop sell
  ;=============================
  
  ;=====
  ; offset number position rightward
  ;=====
  
  .org 0x800350D4
    ori $a1, $zero, 0x000B+1
  
  ;=====
  ; offset "x" quantity indicator
  ;=====
  
  .org 0x80034CD8
;     ori $a3, $zero, 0x0090+(-28)
    ori $a3, $zero, 0x0090+(-16)
  
  ;=============================
  ; generic award
  ;=============================
  
  ; after e.g. phonograph quest completed
  
  ;=====
  ; offset number position rightward
  ;=====
  
  .org 0x8003FEBC
    ori $a1, $zero, 0x000B+1
  
  ;=====
  ; offset "x" quantity indicator
  ;=====
  
;   .org 0x8003FE14
; ;     addu $a3, $zero, $zero
;     li $a3,-16
  
  ;=============================================================================
  ; "days left" marker pos
  ;=============================================================================
  
  daysLeft_numberRightCellOffset equ 1
  
  ;=============================
  ; lab quest list
  ;=============================
  
  .org 0x8003CF70
;     ori $a1,$zero,4
    ori $a1,$zero,(4+daysLeft_numberRightCellOffset)
  
  ;=============================
  ; status screen item creation
  ;=============================
  
  .org 0x80032864
;     ori $a1,$zero,10
    ori $a1,$zero,(10+daysLeft_numberRightCellOffset)
  
  ;=============================================================================
  ; automatic "new road connected" message
  ;=============================================================================
  
  ;=============================
  ; shift second area's name rightward to allow
  ; conjunction to be placed on second line.
  ; new format of message is:
  ; "[name1]
  ;  and [name2]
  ;  are now connected by a road."
  ;=============================
  
  .org 0x8003FB5C
;     ori $a3, $zero, 12
    ori $a3, $zero, 22
  
  ;=============================================================================
  ; swap left/right functions for item quantity selection
  ;=============================================================================
  
  ; original game uses left for "+10" and right for "-10", which is natural
  ; enough if you're japanese but backwards for westerners
  
  ;=============================
  ; standard menus
  ;=============================
  
  .org 0x80018478
;     lhu $v0,buttonFuncAssignments_left
    lhu $v0,buttonFuncAssignments_right
  
  .org 0x80018550
;     lhu $v0,buttonFuncAssignments_right
    lhu $v0,buttonFuncAssignments_left
  
  ;=============================
  ; shop buy interface
  ;=============================
  
  .org 0x80034624
;     lhu $v0,buttonFuncAssignments_left
    lhu $v0,buttonFuncAssignments_right
  
  .org 0x800346CC
;     lhu $v0,buttonFuncAssignments_right
    lhu $v0,buttonFuncAssignments_left
  
  ;=============================
  ; create item menu
  ;=============================
  
  .org 0x80022A20
;     lhu $v0,buttonFuncAssignments_left
    lhu $v0,buttonFuncAssignments_right
  
  .org 0x80022AC0
;     lhu $v0,buttonFuncAssignments_right
    lhu $v0,buttonFuncAssignments_left
  
  ;=============================
  ; debt payment menu
  ;=============================
  
  .org 0x8003D364
;     lhu $v0,buttonFuncAssignments_left
    lhu $v0,buttonFuncAssignments_right
  
  .org 0x8003D420
;     lhu $v0,buttonFuncAssignments_right
    lhu $v0,buttonFuncAssignments_left
  
  ;=============================
  ; char->char item transfer menu
  ;=============================
  
  .org 0x8003E13C
;     lhu $v0,buttonFuncAssignments_left
    lhu $v0,buttonFuncAssignments_right
  
  .org 0x8003E1E8
;     lhu $v0,buttonFuncAssignments_right
    lhu $v0,buttonFuncAssignments_left
  
  ;=============================================================================
  ; unique label for make items "equipment" window
  ;=============================================================================
  
  ; original game recycles the english "equipment" label used for the character
  ; equipment menu on the display that shows what laboratory facilities
  ; will be used to make an item.
  ; while not incorrect, two distinct terms are used in japanese, and the
  ; translation does so as well for clarity: items that a character can equip
  ; are "equipment", while lab facilities are "machinery".
  ; this necessitates adding a new label to be used on the "machinery" display.
  
  .org 0x80023B6C
;     ori $a1, $zero, 0x007F
    ori $a1, $zero, spriteSheet30_machineryLabelId
  
  ;=============================================================================
  ; allow auto text skip
  ;=============================================================================
  
  ;=============================
  ; 
  ;=============================
  
  .org 0x80011B20
    j doAutoTextSkipCheck
    nop
  
  .autoregion
    doAutoTextSkipCheck:
      ; allow buttons to work as auto skip button only if they would work as
      ; a text advance button normally (which should always be the case)
      lhu $v0,textAdvanceButtons
      lhu $v1,buttonsPressed
      andi $v0,(textSkipButtons)
      and $v0,$v1
      beq $v0,$zero,@@noSkip
      nop
        j 0x80011B40
        nop
      @@noSkip:
      ; make up work
      lhu.u $v1,buttonsTriggered
      j 0x80011B28
      lhu.l $v1,buttonsTriggered
      
      
  .endautoregion
  
  ;=============================================================================
  ; overworld speedups
  ;=============================================================================
  
  ;=============================
  ; end-of-turn idle period
  ;=============================
  
  .org 0x80027518
    j doTurnEndIdleSkipCheck
    nop
  
  .autoregion
    doTurnEndIdleSkipCheck:
      ; if idle time remaining and skip button pressed, loop call
      lw $v1,0x8007A704
      nop
      beq $v1,$zero,@@done
      lhu $v1,buttonsPressed
      nop
      andi $v1,actionSkipButtons
      beq $v1,$zero,@@done
      nop
      
        j 0x800274D4
        nop
      
      @@done:
      jr $ra
      nop
  .endautoregion
  
  ;=============================
  ; end-of-turn idle period
  ; (after moving)
  ;=============================
  
  .org 0x80026C74
    j doTurnEndIdleAfterMoveSkipCheck
    nop
  
  .autoregion
    doTurnEndIdleAfterMoveSkipCheck:
      ; v1 = pointer to timer
      la $v1,0x8007A704
      lw $v0,0($v1)
      nop
      beq $v0,$zero,@@done
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
      
        ; clear timer
        sw $zero,0($v1)
        addu $v0,$zero,$zero
      
      @@done:
      ; make up work
      j 0x80026C84
      nop
  .endautoregion
  
  ;=============================
  ; start-of-new-turn idle
  ; period
  ;=============================
  
  .org 0x80021004
    j doNewTurnIdleSkipCheck
    nop
  
  .autoregion
    doNewTurnIdleSkipCheck:
      ; v0 = timer
      lw $v0,0x80074568
      nop
      beq $v0,$zero,@@done
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
      
        ; clear timer
        sw $zero,0x80074568
        addu $v0,$zero,$zero
      
      @@done:
      ; make up work
      j 0x80021010
      nop
  .endautoregion
  
  ;=============================
  ; stamina regen
  ;=============================
  
  .org 0x800274CC
    j doStaminaRegenSkipCheck
    nop
  
  .autoregion
    doStaminaRegenSkipCheck:
      ; if stamina remaining and skip button pressed, loop call
      lw $v1,0x8007A708
      nop
      beq $v1,$zero,@@done
      lhu $v1,buttonsPressed
      nop
      andi $v1,actionSkipButtons
      beq $v1,$zero,@@done
      nop
      
        j 0x8002735C
        nop
      
      @@done:
      jr $ra
      nop
  .endautoregion
  
  ;=============================
  ; stamina stat-up message
  ;=============================
  
  .org 0x80026BE4
    j doStatUpIdleSkipCheck
    nop
  
  .autoregion
    doStatUpIdleSkipCheck:
      ; make up work
      ; v0 = timer
      lw $v0,0x80074E74
      nop
      
      ; if idle time remaining and skip button pressed, clear timer
      ble $v0,$zero,@@done
      lhu $v1,buttonsPressed
      nop
      andi $v1,actionSkipButtons
      beq $v1,$zero,@@done
      nop
      
        ; clear timer
        sw $zero,0x80074E74
        ; "return" updated timer value to calling code
        addu $v0,$zero,$zero
      
      @@done:
      j 0x80026BF0
      nop
  .endautoregion
  
  ;=============================
  ; road-find stat up message
  ;=============================

;   roadFindPopup_minDisplayTime equ 20
  
  .org 0x80027A24
    j doRoadFindStatUpSkipCheck
    nop
  
  .autoregion
    doRoadFindStatUpSkipCheck:
      ; a0 = timer
      lw $a0,0x8007A704
      nop
      beq $a0,$zero,@@done
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
      
        ; clear timer
        sw $zero,0x8007A704
        addu $a0,$zero,$zero
        
;         ble $a0,roadFindPopup_minDisplayTime,@@done
;         nop
;         
;         li $a0,roadFindPopup_minDisplayTime
;         sw $a0,0x8007A704
      
      @@done:
      ; make up work
      j 0x80027A2C
      nop
  .endautoregion
  
  ;=============================
  ; road-finding pause
  ;=============================
  
  .org 0x80027BD0
    j doRoadFindPauseSkipCheck
    nop
  
  .autoregion
    doRoadFindPauseSkipCheck:
      ; a0 = timer
      lw $v0,0x80074E78
      nop
      beq $v0,$zero,@@done
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
      
        ; clear timer
        sw $zero,0x80074E78
        addu $v0,$zero,$zero
        
;         ble $a0,roadFindPopup_minDisplayTime,@@done
;         nop
;         
;         li $a0,roadFindPopup_minDisplayTime
;         sw $a0,0x8007A704
      
      @@done:
      ; make up work
      j 0x80027BDC
      nop
  .endautoregion
  
  ;=============================
  ; road-finding messages
  ;=============================
  
;   .org 0x80027B54
;     j doOverworldRoadFindSkipCheck
;     nop
;   
;   .autoregion
;     doOverworldRoadFindSkipCheck:
;       ; allow buttons to work as auto skip button only if they would work as
;       ; a text advance button normally (which should always be the case)
;       lhu $v0,textAdvanceButtons
;       lhu $v1,buttonsPressed
;       andi $v0,(actionSkipButtons)
;       and $v0,$v1
;       beq $v0,$zero,@@noSkip
;       nop
;         j 0x80027B74
;         nop
;       @@noSkip:
;       ; make up work
;       lhu.u $v1,buttonsTriggered
;       j 0x80027B5C
;       lhu.l $v1,buttonsTriggered
;   .endautoregion

  roadFindMessage_minDisplayTime equ 8
  
  .org 0x80027B7C
    j doOverworldRoadFindSkipCheck
    nop
  
  .autoregion
    doOverworldRoadFindSkipCheck:
      ; make up work
      lw $v0,0x80074E78
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
        ble $v0,roadFindMessage_minDisplayTime,@@done
        nop
        
        li $v0,roadFindMessage_minDisplayTime
        sw $v0,0x80074E78
        
      @@done:
      j 0x80027B88
      nop
  .endautoregion
  
  ;=============================
  ; item create success/failure popup
  ;=============================
  
  itemCreatePopup_minDisplayTime equ 0
  
  .org 0x80028318
    j doItemCreateSuccessSkipCheck
    nop
  
  .autoregion
    doItemCreateSuccessSkipCheck:
      ; make up work
      lw $a1,0x8007A70C
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x8007A70C
;         addu $a1,$zero,$zero
        
        ble $a1,itemCreatePopup_minDisplayTime,@@done
        nop
        
        li $a1,itemCreatePopup_minDisplayTime
        sw $a1,0x8007A70C
      
      @@done:
      j 0x80028324
      nop
  .endautoregion
  
  ;=============================
  ; item create success/failure message
  ;=============================
  
  itemCreateMessage_minDisplayTime equ 8
  
  .org 0x80028678
    j doItemCreateSuccessMsgSkipCheck
    nop
  
  .autoregion
    doItemCreateSuccessMsgSkipCheck:
      ; make up work
      la $s0,0x8007A704
      lw $v0,0($s0)
      nop
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
      
;         sw $zero,0($s0)
;         addu $v0,$zero,$zero
        
        ble $v0,itemCreateMessage_minDisplayTime,@@done
        nop
        
        li $v0,itemCreateMessage_minDisplayTime
        sw $v0,0($s0)
      
      @@done:
      j 0x80028688
      nop
  .endautoregion
  
  ;=============================
  ; first-time-item-create stat up popup
  ;=============================
  
  itemFirstCreatePopup_minDisplayTime equ 0
  
  .org 0x8002870C
    j doItemFirstCreateSuccessSkipCheck
    nop
  
  .autoregion
    doItemFirstCreateSuccessSkipCheck:
      ; make up work
      lw $v0,0x8007A704
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x8007A704
;         addu $v0,$zero,$zero
        
        ble $v0,itemFirstCreatePopup_minDisplayTime,@@done
        nop
        
        li $v0,itemFirstCreatePopup_minDisplayTime
        sw $v0,0x8007A704
      
      @@done:
      j 0x80028714
      nop
  .endautoregion
  
  ;=============================
  ; item create in progress message
  ;=============================
  
  itemCreateProgressMessage_minDisplayTime equ 0
  
  .org 0x8002852C
    j doItemCreateProgressMsgSkipCheck
    nop
  
  .autoregion
    doItemCreateProgressMsgSkipCheck:
      ; make up work
      lw $v0,0x8007A704
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
      
;         sw $zero,0x8007A704
;         addu $v0,$zero,$zero
        
        ble $v0,itemCreateProgressMessage_minDisplayTime,@@done
        nop
        
        li $v0,itemCreateProgressMessage_minDisplayTime
        sw $v0,0x8007A704
      
      @@done:
      j 0x80028538
      nop
  .endautoregion
  
  ;=============================
  ; item get popup
  ;=============================
  
  itemGetPopup_minDisplayTime equ 0
  
  .org 0x80028EDC
    j doGetPopupSkipCheck
    nop
  
  .autoregion
    doGetPopupSkipCheck:
      ; make up work
      lw $v0, 0x0078($s0)
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0078($s0)
;         addu $v0,$zero,$zero
        
        ble $v0,itemGetPopup_minDisplayTime,@@done
        nop
        
        li $v0,itemGetPopup_minDisplayTime
        sw $v0,0x0078($s0)
      
      @@done:
      j 0x80028EE4
      nop
  .endautoregion
  
  ;=============================
  ; item get message
  ;=============================
  
  itemGetMessage_minDisplayTime equ 8
  
  .org 0x800290A0
    j doGetMessageSkipCheck
    nop
  
  .autoregion
    doGetMessageSkipCheck:
      ; make up work
      lw $v0, 0x0000($v1)
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0000($v1)
;         addu $v0,$zero,$zero
        
        ble $v0,itemGetMessage_minDisplayTime,@@done
        nop
        
        li $v0,itemGetMessage_minDisplayTime
        sw $v0,0x0000($v1)
      
      @@done:
      j 0x800290A8
      nop
  .endautoregion
  
  ;=============================
  ; work stamina depletion
  ; (money payment?)
  ;=============================
  
  .org 0x80029720
    j doWorkStaminaDepleteSkipCheck
    addu $at, $at, $v0
  
  .autoregion
    doWorkStaminaDepleteSkipCheck:
      ; make up work: write updated stamina depletion counter
      sh $v1, 0x7206($at)
      
      ; do nothing if remaining depletion amount zero
      beq $v1,$zero,@@done
      ; if skip button pressed, loop depletion until done
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0000($v1)
;         addu $v0,$zero,$zero

;         lhu $v0,0x80077206
        
        j 0x80029698
        nop
      
      @@done:
      j 0x80029728
      nop
  .endautoregion
  
  ;=============================
  ; work stamina depletion 2
  ; (item payment?)
  ;=============================
  
  .org 0x800299D4
    j doWork2StaminaDepleteSkipCheck
    addu $at, $at, $v0
  
  .autoregion
    doWork2StaminaDepleteSkipCheck:
      ; make up work: write updated stamina depletion counter
      sh $v1, 0x7206($at)
      
      ; do nothing if remaining depletion amount zero
      beq $v1,$zero,@@done
      ; if skip button pressed, loop depletion until done
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0000($v1)
;         addu $v0,$zero,$zero

;         lhu $v0,0x80077206
        
        j 0x8002994C
        nop
      
      @@done:
      j 0x800299DC
      nop
  .endautoregion
  
  ;=============================
  ; gather stamina depletion
  ;=============================
  
  .org 0x80028ED4
    j doGatherStaminaDepleteSkipCheck
    addu $at, $at, $v0
  
  .autoregion
    doGatherStaminaDepleteSkipCheck:
      ; make up work: write updated stamina depletion counter
      sh $v1, 0x7206($at)
      
      ; do nothing if remaining depletion amount zero
      beq $v1,$zero,@@done
      ; if skip button pressed, loop depletion until done
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0000($v1)
;         addu $v0,$zero,$zero

;         lhu $v0,0x80077206
        
        j 0x80028E4C
        nop
      
      @@done:
      j 0x80028EDC
      nop
  .endautoregion
  
  ;=============================
  ; work payment money get popup
  ;=============================
  
  workPaymentMoneyGetPopup_minDisplayTime equ 0
  
  .org 0x80029760
    j doWorkPaymentMoneyGetPopupSkipCheck
    nop
  
  .autoregion
    doWorkPaymentMoneyGetPopupSkipCheck:
      ; make up work
      lw $v0, 0x8007A704
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x8007A704
;         addu $v0,$zero,$zero
        
        ble $v0,workPaymentMoneyGetPopup_minDisplayTime,@@done
        nop
        
        li $v0,workPaymentMoneyGetPopup_minDisplayTime
        sw $v0,0x8007A704
      
      @@done:
      j 0x8002976C
      nop
  .endautoregion
  
  ;=============================
  ; work payment money get message
  ;=============================
  
  workPaymentMoneyGetMessage_minDisplayTime equ 8
  
  .org 0x80029C94
    j doWorkPaymentMoneyGetMessageSkipCheck
    nop
  
  .autoregion
    doWorkPaymentMoneyGetMessageSkipCheck:
      ; make up work
      lw $v0, 0($s0)
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0000($s0)
;         addu $v0,$zero,$zero
        
        ble $v0,workPaymentMoneyGetMessage_minDisplayTime,@@done
        nop
        
        li $v0,workPaymentMoneyGetMessage_minDisplayTime
        sw $v0,0x0000($s0)
      
      @@done:
      j 0x80029C9C
      nop
  .endautoregion
  
  ;=============================
  ; work payment money get post-pause
  ;=============================
  
  workPaymentMoneyGetPostPause_minDisplayTime equ 0
  
  .org 0x80029CB4
    j doWorkPaymentMoneyGetPostPauseMessageSkipCheck
    nop
  
  .autoregion
    doWorkPaymentMoneyGetPostPauseMessageSkipCheck:
      ; make up work
      lw $v0, 0x8007A704
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0000($v1)
;         addu $v0,$zero,$zero
        
        ble $v0,workPaymentMoneyGetPostPause_minDisplayTime,@@done
        nop
        
        li $v0,workPaymentMoneyGetPostPause_minDisplayTime
        sw $v0,0x8007A704
      
      @@done:
      j 0x80029CC0
      nop
  .endautoregion
  
  ;=============================
  ; work payment item get popup
  ;=============================
  
  workPaymentItemGetPopup_minDisplayTime equ 0
  
  .org 0x80029A14
    j doWorkPaymentItemGetPopupSkipCheck
    nop
  
  .autoregion
    doWorkPaymentItemGetPopupSkipCheck:
      ; make up work
      lw $v0, 0x8007A704
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x8007A704
;         addu $v0,$zero,$zero
        
        ble $v0,workPaymentItemGetPopup_minDisplayTime,@@done
        nop
        
        li $v0,workPaymentItemGetPopup_minDisplayTime
        sw $v0,0x8007A704
      
      @@done:
      j 0x80029A20
      nop
  .endautoregion
  
  ;=============================
  ; work payment item get message
  ;=============================
  
  workPaymentItemGetMessage_minDisplayTime equ 8
  
  .org 0x80029DB4
    j doWorkPaymentItemGetMessageSkipCheck
    nop
  
  .autoregion
    doWorkPaymentItemGetMessageSkipCheck:
      ; make up work
      lw $v0, 0x0000($v1)
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0000($v1)
;         addu $v0,$zero,$zero
        
        ble $v0,workPaymentItemGetMessage_minDisplayTime,@@done
        nop
        
        li $v0,workPaymentItemGetMessage_minDisplayTime
        sw $v0,0x0000($v1)
      
      @@done:
      j 0x80029DBC
      nop
  .endautoregion
  
  ;=============================
  ; work payment item get post-pause
  ;=============================
  
  workPaymentItemGetPostPause_minDisplayTime equ 0
  
  .org 0x80029DD4
    j doWorkPaymentItemGetPostPauseMessageSkipCheck
    nop
  
  .autoregion
    doWorkPaymentItemGetPostPauseMessageSkipCheck:
      ; make up work
      lw $v0, 0x8007A704
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0000($v1)
;         addu $v0,$zero,$zero
        
        ble $v0,workPaymentItemGetPostPause_minDisplayTime,@@done
        nop
        
        li $v0,workPaymentItemGetPostPause_minDisplayTime
        sw $v0,0x8007A704
      
      @@done:
      j 0x80029DE0
      nop
  .endautoregion
  
  ;=============================
  ; final pause at end of
  ; character's turn
  ;=============================
  
  charTurnFinalPause_minDisplayTime equ 0
  
  .org 0x8001902C
    j doCharTurnFinalPauseMessageSkipCheck
    nop
  
  .autoregion
    doCharTurnFinalPauseMessageSkipCheck:
      ; make up work
      lhu $v0, 0x0000($s2)
      
      ; if skip button pressed, clear timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
        
;         sw $zero,0x0000($s2)
;         addu $v0,$zero,$zero
        
        ble $v0,charTurnFinalPause_minDisplayTime,@@done
        nop
        
        li $v0,charTurnFinalPause_minDisplayTime
        sw $v0,0x0000($s2)
      
      @@done:
      j 0x80019034
      nop
  .endautoregion
  
  ;=============================
  ; movement
  ;=============================
  
  .org 0x8002685C
    j doOverworldMoveSkipCheck
    nop
  
  .autoregion
    doOverworldMoveSkipCheck:
      ; make up work; set default timer
      li $v0,0x0014
;       sw $zero,currentOverworldMoveIsAccelerated
      
      ; if skip button pressed, use lower timer
      lhu $t0,buttonsPressed
      nop
      andi $t0,actionSkipButtons
      beq $t0,$zero,@@done
      nop
      
        ; double move speed
        li $v0,0xA
;         sw $v0,currentOverworldMoveIsAccelerated
        
        ; HACK: the above change does not affect the stamina reduction rate.
        ; if we do nothing else, the player will lose half the stamina amount
        ; they should. compensate by doubling the stamina cost (which is in
        ; $v1 at this point).
;         lw $v1,0x8007A70C
        sll $v1,1
      
      @@done:
      ; make up work
      j 0x80026864
      lui $at,0x8008
    
;     currentOverworldMoveIsAccelerated:
;       .dw 0x00000000
  .endautoregion
  
  ;=============================================================================
  ; add icons on area summary window to indicate available requests
  ;=============================================================================
  
  ; original game provides no way of telling where requests are available except
  ; to send somebody there and check.
  ; that's fine in the early game where you can do that in one or two turns,
  ; but easily becomes the worst part of the experience once you unlock the
  ; final region, which adds over a dozen(!) request spots, all of which must
  ; be toured continually since any request you complete may silently unlock
  ; a new one anywhere else on the map.
  ; 
  ; to reduce this frustration, the area summary screen/area list (accessed by
  ; clicking on an area on the map) will now show an icon next to a sub-area's
  ; name if it has any non-accepted requests, allowing you to find areas you
  ; need to go check without having to actually send somebody there.
  ;
  ; while this does technically affect the game balance, since there's a time
  ; limit and this means you don't have to burn days just searching the map
  ; for new requests, the time limit is so generous that it's pretty much a
  ; non-factor anyway, so I'm not inclined to worry too much about it.
  
  ;=============================
  ; when initializing area list,
  ; check for requests
  ;=============================
  
  ;=====
  ; init internal list when starting
  ;=====
  
  .org 0x80042118
    j areaListReqIcon_initList
    nop
  
  .autoregion
    areaListReqIcon_initList:
      li $v0,0xFFFFFFFF
      sw $v0,areaListReqIcon_subAreaList
      sw $v0,areaListReqIcon_subAreaList+4
      sb $zero,areaListReqIcon_currentIndex
      
      ; make up work
      lw $v1, 0x0000($s0)
      j 0x80042120
      ori $v0, $zero, 0x001D
    
    ; array of 4 entries for area's sub-areas
    areaListReqIcon_subAreaList:
      .dh 0xFFFF,0xFFFF,0xFFFF,0xFFFF
    areaListReqIcon_currentIndex:
      .db 0x00
    areaListReqIcon_currentAreaReqCount:
      .db 0x00
    areaListReqIcon_currentAreaReqListPos:
      .db 0x00
    .align 4
  .endautoregion
  
  ;=====
  ; for unlocked areas, check for requests and flag if present
  ;=====
  
  .org 0x800421A4
    j areaListReqIcon_checkForListAdd
    nop
  
  .autoregion
    ; at entry:
    ; - s1 = sub-area id that was just checked and found to be unlocked
    ; - 0($s0) = area id
    areaListReqIcon_checkForListAdd:
      ; a0 = area id
      lw $a0,0($s0)
      addu $a1,$s1,$zero
      
      ; HACK: special cases
      
      ; area == 0x10 && subarea == 0 (caines mine quarry)
      ; requests here are disabled after reputation 350 (CHECK), so don't show
      ; the icon after that
      bne $a0,0x10,@@notCainesMine
      lw $v0,toys_labReputation
        bne $a1,0,@@notCainesMineQuarry
        nop
          bge $v0,350,@@reqListCheckLoop_end
          nop
        @@notCainesMineQuarry:
      @@notCainesMine:
      
      ; if area id == 0x16 and sub-area id == 3 (jim's house),
      ; do nothing if lab reputation is less than 200.
      ; jim's first request seems to be internally set to become available at
      ; reputation 199(?), but the game itself doesn't appear to unlock
      ; the request menu at his house until reputation 200.
      bne $a0,0x16,@@notLakesideFarm
      lw $v0,toys_labReputation
        bne $a1,3,@@notJimsHouse
        nop
          blt $v0,200,@@reqListCheckLoop_end
          nop
        @@notJimsHouse:
      @@notLakesideFarm:
      
      ; area == 0x21 && subarea == 0 (mountain hut potter's hut)
      ; requests here are disabled after reputation 350, so don't show
      ; the icon after that
      bne $a0,0x21,@@notMountainHut
      lw $v0,toys_labReputation
        bne $a1,0,@@notPottersHut
        nop
          bge $v0,350,@@reqListCheckLoop_end
          nop
        @@notPottersHut:
      @@notMountainHut:
      
      ; area == 0x26 && subarea == 1 (residential district street corner)
      ; requests here are disabled after reputation 300, so don't show
      ; the icon after that
      bne $a0,0x26,@@notResidentialDistrict
      lw $v0,toys_labReputation
        bne $a1,1,@@notResidentialDistrictStreetCorner
        nop
          bge $v0,300,@@reqListCheckLoop_end
          nop
        @@notResidentialDistrictStreetCorner:
      @@notResidentialDistrict:
      
      ; area == 0x31 && subarea == 1 (caines harbor shipyard)
      ; shipping container quest is set to be available at 260, but the
      ; request menu isn't enabled until 300.
      bne $a0,0x31,@@notCainesHarbor
      lw $v0,toys_labReputation
        bne $a1,1,@@notShipyard
        nop
          blt $v0,300,@@reqListCheckLoop_end
          nop
        @@notShipyard:
      @@notCainesHarbor:
      
      ; a1 = sub-area id
      jal getRequestsAvailableInArea
      nop
      
      ; now:
      ; v0 = number of unlocked requests in this sub-area
      ; (*0x80079128) is populated with the request list, which consists of
      ; halfword request IDs followed by two dummy bytes (4 bytes per entry).
      ; this appears to be a fixed pointer that uses memory reserved
      ; specifically for this list, so we don't have to worry about
      ; causing any problems by using it.
      
      ; if no requests unlocked in area, do nothing
      beq $v0,$zero,@@reqListCheckLoop_end
      nop
      
      ; we have no permanent registers available here but need the request
      ; count to survive a function call, so save it to memory
      sb $v0,areaListReqIcon_currentAreaReqCount
      sb $zero,areaListReqIcon_currentAreaReqListPos
      
      @@reqListCheckLoop:
        lbu $t1,areaListReqIcon_currentAreaReqListPos
        lw $t0,toys_reqListMemPtr
        ; get current position in request list
        sll $t1,2
        addu $t0,$t1
        ; a0 = request id
        lhu $a0,0($t0)
        
        ; check request status
        jal getRequestStatus
        nop
        
        ; get current position in output list
        lbu $t0,areaListReqIcon_currentIndex
        la $t1,areaListReqIcon_subAreaList
        sll $t0,1
        addu $t1,$t0
        
        ; if result == -1, success: area contains at least one request
        ; that's unlocked and hasn't been accepted
        bne $v0,-1,@@reqNotMatched
        ; save matched sub-area's id to list so we know it exists when
        ; later calculating target position for the icon
        sb $s1,0($t1)
          ; flag as having requests
          j @@reqListCheckLoop_end
          sb $zero,1($t1)
        @@reqNotMatched:
        
        ; --count, ++pos
        lbu $t0,areaListReqIcon_currentAreaReqCount
        lbu $t1,areaListReqIcon_currentAreaReqListPos
        addiu $t0,-1
        addiu $t1,1
        sb $t0,areaListReqIcon_currentAreaReqCount
        sb $t1,areaListReqIcon_currentAreaReqListPos
        
        ; stop if all requests checked
        bne $t0,$zero,@@reqListCheckLoop
        nop
      @@reqListCheckLoop_end:
      
      ; ++currentIndex
      lbu $t0,areaListReqIcon_currentIndex
      sb.u $t0,areaListReqIcon_currentIndex
      addiu $t0,1
      sb.l $t0,areaListReqIcon_currentIndex
      
      @@done:
      ; make up work
      lw $v0, 0x0010($s2)
      j 0x800421AC
      addiu $s3, $s3, 0x0010
  .endautoregion
  
  ;=============================
  ; render icons for sub-areas
  ; that have requests
  ;=============================
  
  ;=====
  ; 
  ;=====
  
  .org 0x80042290
    j areaListReqIcon_renderIcons
    nop
  
  .autoregion
    areaListReqIcon_renderIcons:
      ; counter for subareas
      li $s4,0
      ; window state struct pointer
;       lw $v1,0x80071A68
;       lw $a0,0x80071B30
;       sll $v0,$v1,4
;       addu $v0,$v1
;       lw $v1,0x48($a0)
;       sll $v0,2
;       addu $v0,$v1
;       lw $v0,0x24($v0)
;       nop
; ;      sw $v0,0x28($s2)
;       lw $v1,0x80071A6C($v1)
;       addu $s5,$v0
      lw $s5, 0x0028($s2)
      @@loop:
        la $t0,areaListReqIcon_subAreaList
        sll $t1,$s4,1
        addu $t0,$t1
        
        lbu $v0,0($t0)
        lbu $v1,1($t0)
        beq $v0,0xFF,@@noIcon
        nop
        beq $v1,0xFF,@@noIcon
        nop
          ; a0 = window state
          addu $a0,$s5,$zero
          la $a1,areaListReqIcon_windowX
          la $a2,areaListReqIcon_windowY
          jal getWindowXy
          nop
          
          ; struct base
          li $a0,0x800723E0
          
          ; for whatever reason, renderSpriteFromSheet wants its
          ; x/y offsets relative to the center of the screen,
          ; so we have to subtract half the width/height (160/120) to get
          ; the position we want
          
          ; x-pos
          lw $v0,areaListReqIcon_windowX
          nop
          addiu $v0,16
;           sw $v0,0x800723F0
          addiu $v0,-160
          sw $v0,0x10($a0)
          
          ; y-pos
          lw $v0,areaListReqIcon_windowY
          sll $t0,$s4,4
          addu $v0,$t0
          addiu $v0,39
;           sw $v0,0x800723F4
          addiu $v0,-120
          sw $v0,0x14($a0)
          
          ; target id
          ; TODO
          li $v0,spriteSheet30_areaListReqMarker
;           sw $v0,0x800723E4
          sw $v0,0x4($a0)
          
          ; priority
          lhu $v0,0xAE($s5)
          nop
;           sw $v0,0x800723FC
          sw $v0,0x1C($a0)
          
          ; intermediate space
          li $a2,0x1F800000
          
          ; ??? rendering parity????
          lw $v1,0x80078FEC
          li $v0,0x8007AB48
          sll $a1,$v1,2
          addu $a1,$v1
          sll $a1,2
          jal renderSpriteFromSheet
          addu $a1,$v0
        @@noIcon:
        
        addiu $s4,1
        bne $s4,4,@@loop
        nop
      
      ; make up work
      lw $s5, 0x0028($s2)
      j 0x80042298
      lui $v0, 0x8008
      
    areaListReqIcon_windowX:
      .dw 0x00000000
    areaListReqIcon_windowY:
      .dw 0x00000000
    .align 4
  .endautoregion
  
  ;=============================================================================
  ; initialize user settings to match actual defaults
  ;=============================================================================
  
  ; original game defaults the "+square" cursor speed to 2.
  ; however, the actual "settings value" is initialized to 1; when the config
  ; menu is opened, that value is read and immediately overwrites the default
  ; of 2. in other words, the speed at which the cursor moves is fast when
  ; a new game is started, but becomes slower if the settings menu is opened,
  ; even if the settings aren't changed at all.
  ; 
  ; we initialize the settings value to 2 to match the actual default.
  ; (this also affects the reset value used when triangle is pressed in the
  ; config menu to reset to the default)
  
  .org 0x800118AC
;    lw $v1,0x80000088
    li $v1,0x80000088&(~0x00000038)|(2<<3)
  
  ;=============================================================================
  ; fix item completion calculation
  ;=============================================================================
  
  ; original game computes item completion percentage as (acquiredItems/506),
  ; where 506 is the total number of items in the game.
  ; however, some of them appear to be unobtainable, making it impossible
  ; to get 100% item completion:
  ; - 時計「夕暮れ時」
  ; - イヤリング
  ; - ジュリエス樽
  ; - ボルネリ樽
  ; - ジュリエス
  ; - ボルネリ
  ; - ラフスケッチ
  ; - 小粒のブドウ
  ; so, we're lowering the factor to allow 100% completion.
  
;  totalNumItems equ 506
  totalNumItems equ 498
  ; we're computing the multiplication factor for a fixed-width division;
  ; original value is 0x81848DA9
;  itemRateConversionFactor equ round((0xFFFFFFFFFFFF/totalNumItems)/256.0)
  ; oh ffs, just rounding as above yields 99.9% for 498 items.
  ; GOOD THING I CHECKED!!!!
  ; oh, and armips doesn't include ceil() as a builtin just for good measure.
  ; and trying to implement it myself actually crashes the assembler!
  ; wow!
  ; you can run the function and get the right answer, and you can show it
  ; using a print statement, but want to actually use it as a constant in code?
  ; hahaha no!!!
  ; i had to manually implement ceil() as a builtin within armips itself to get
  ; this utterly simple task to work. absolutely ridiculous.
  itemRateConversionFactor equ (ceil((float(0xFFFFFFFFFFFF)/float(totalNumItems))/256.0))
  
  .org 0x80045D6C
    li $v1,itemRateConversionFactor
  
  ;=============================================================================
  ; fix request completion calculation
  ;=============================================================================
  
  ; original game recognizes 207 requests, and uses that to determine
  ; your request completion percentage.
  ; however, two of them aren't used (the last one and "please miracle me").
  ; lower the factor used here to account for this so 100% is "possible"...
  ; except actually it's not because this value gets reset after clearing
  ; the game, and some requests are route-exclusive such that you can never
  ; play all requests in a single playthrough.
  ; but at least now the number is slightly more reflective of reality?
  
  .org 0x80045E18
    j debug_requestCompletionPercentageFix
    sll $v0, $v0, 3
  
  .autoregion
    debug_requestCompletionPercentageFix:
      ; HACK: the original game loads the total request count from FILELINK file 4
      ; (at offset 0x0C) instead of using a hardcoded constant.
      ; i have no idea what else that value might be used for and changing
      ; it there risks breaking other things unexpectedly, so we specifically
      ; lower it by 2 in code only here.
      addiu $v1,-2
      
      ; make up work
      j 0x80045E20
      divu $v0, $v1
  .endautoregion
  
  ; TODO: one japanese blog claims that the road discovery rate can go
  ; *over* 100%.
  ; i don't know how that could be possible; it may require repeat playthroughs
  ; on a single file, if indeed this isn't some weird misinformation.
  
  ;=============================================================================
  ; DEBUG: show certain hidden stats on character status screen
  ;=============================================================================
  
  .if asm_debug_hiddenStatsDisplayOn != 0
  
    ;=============================
    ; 
    ;=============================
  
    .org 0x8001BADC
      j debug_showHiddenStats
      nop
    
    .autoregion
      debug_showHiddenStats:
        lhu $a2,buttonsPressed
        nop
        andi $a2,(button_l2|button_r2)
        bne $a2,(button_l2|button_r2),@@done
        nop
        
        ; a2 = lab reputation
        lhu $a2,toys_labReputation
        ; a0 = x
        li $a0,32
        ; a1 = y
        li $a1,24
        ; a3 = ?
        li $a3,0xD
        ; sp+0x10 = ?
        sw $zero,0x10($sp)
        jal renderNum8x8
        ; sp+0x14 = ?
        sw $zero,0x14($sp)
        
        ; v0 = CharState pointer
        addu $v0,$s1,$s4
        ; a2 = selected character's reputation
        lhu $a2,CharState_stat_reputation($v0)
        ; a0 = x
        li $a0,64
        ; a1 = y
        li $a1,24
        ; a3 = ?
        li $a3,0xD
        ; sp+0x10 = ?
        sw $zero,0x10($sp)
        jal renderNum8x8
        ; sp+0x14 = ?
        sw $zero,0x14($sp)
        
        @@done:
        
        ; make up work
        lw $ra, 0x004C($sp)
        j 0x8001BAE4
        lw $fp, 0x0048($sp)
    .endautoregion
    
  .endif
  
  
;============================================================================
; !! END OF MAIN EXE
.close
;============================================================================
  
;============================================================================
; other files to include
;============================================================================

; .include "asm/LONGMAP.BIN.asm"
; .include "asm/OMAKE.BIN.asm"
; .include "asm/BMS096.BIN.asm"
; .include "asm/ALBUM.BIN.asm"

;============================================================================
; FILELINK 13
;============================================================================
  
; this probably contains script data for various system stuff
  
.open "out/rsrc_raw/FILELINK/13.bin", 0
  
  ;=============================
  ; dimensions of character
  ; action menu
  ;=============================
  
  ; i was going to widen this to accommodate longer strings, but unfortunately,
  ; the speed of the window open animation doesn't scale to the size of the
  ; window, so larger windows take longer to open.
  ; this is an extremely commonly accessed menu (used pretty much every turn),
  ; and the extra delay from expanding it is enough to be annoying and cause
  ; missed presses from hitting the button too soon.
  ; while the game does provide the option to speed up or remove this animation,
  ; there's no guarantee anybody will use it, so it's better to just leave this
  ; as it is.
  
;   .org 0xE88+0x0C
;     ; width (in characters, i.e. 12px units)
;     .dh 0x06+3
;     ; "height" (dummy)
;     .dh 0x00
  
  ;=============================
  ; dimensions of lab main menu
  ;=============================
  
  .org 0x23DC+0x0C
    ; width (in characters, i.e. 12px units)
    .dh 0x04+3
    ; "height" (dummy)
    .dh 0x00
  
  ;=============================
  ; character equipment menu: 
  ; window label sprite def id
  ;=============================
  
;   .org 0x1BBC
;     .db 0x7F
  
.close

;============================================================================
; FILELINK 14
;============================================================================
  
; this probably script data for area visits?
  
.open "out/rsrc_raw/FILELINK/14.bin", 0
  
  ;=============================
  ; dimensions of area talk menu
  ;=============================
  
  .org 0x1A8C+0x0C
    ; width (in characters, i.e. 12px units)
    .dh 0x08+2
    ; "height" (dummy)
    .dh 0x00
  
.close

