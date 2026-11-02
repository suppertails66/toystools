;========================================
; function declarations
;========================================

  ;=======================
  ; 
  ;=======================
      
;       testFunc1:
;         ; bear in mind that definitions generated here are only available to
;         ; code that lexically follows this.
;         ; it's acting exactly as a function declaration.
;         
;         ; order:
;         ; - wasted stack
;         ; - internal variables
;         ; - saved regs
;         ; - params to this function (not self-allocated)
;         ; declarations MUST follow this order or results will be wrong
;         ; (macros that handle variable definition generation assume wasted
;         ; stack size is finalized and add it to the generated total, etc.)
;         
;         ; generates definition "testFunc1_totalStackSize" = 0
; ;         START_FUNC_DECLARATION "testFunc1"
; ;           ; alloc this many bytes at sp+0 for called functions' params.
; ;           ; a compiler would know which functions are called and allocate
; ;           ; only as much space as needed, but we have to do it manually.
; ;           FUNC_WASTEDSTACK (baseWastedStack+4)
; ;           
; ;           START_FUNC_VARS
; ;             ; generates definition "testFunc1_testWord" = 20
; ;             FUNCVAR_DW "testWord"
; ;             ; generates definition "testFunc1_testHalf" = 24
; ;             FUNCVAR_DH "testHalf"
; ;             ; generates definition "testFunc1_testByte" = 26
; ;             FUNCVAR_DB "testByte"
; ;           ; generates definition "testFunc1_totalVarStackSize" = 8
; ;           ; generates definition "testFunc1_varStackEnd" = 28
; ;           END_FUNC_VARS
; ;           
; ;           ; generates definitions
; ;           ; - "testFunc1_regSaveString" = "ra/s0/s1/s2"
; ;           ; - "testFunc1_savedRegsSize" = 16
; ;           ; - "testFunc1_savedRegsEnd" = 44
; ;           FUNC_SAVEREGS "ra/s0/s1/s2"
; ;           
; ;           ; if params exist, they're expected to begin at stack+0x10
; ;           ; in the invocation?
; ;           ; i.e. any function that calls something should allocate
; ;           ; at least 0x14 bytes on the stack for that purpose (or more
; ;           ; depending on the maximum number of parameters used by a called
; ;           ; function).
; ;           ; but that's getting into "you really need to just use a compiler"
; ;           ; territory.
; ;           START_FUNC_PARAMS baseWastedStack
; ;             ; generates definition "testFunc1_testParam1_raw" = 0
; ;             ; generates definition "testFunc1_testParam1_internal" = 60
; ;             ; generates definition "testFunc1_testParam1_external" = 16
; ;             ; generates definition "testFunc1_testParam1_size" = 4
; ;             FUNCPARAM_DW "testParam1"
; ;             ; generates definition "testFunc1_testParam2_raw" = 4
; ;             ; generates definition "testFunc1_testParam2_internal" = 64
; ;             ; generates definition "testFunc1_testParam2_external" = 20
; ;             ; generates definition "testFunc1_testParam2_size" = 4
; ;             FUNCPARAM_DH "testParam2"
; ;           END_FUNC_PARAMS
; ;         END_FUNC_DECLARATION
; ;         
; ;         printVar "testFunc1_testWord"
; ;         printVar "testFunc1_testHalf"
; ;         printVar "testFunc1_testByte"
; ;         printVar "testFunc1_testParam1_internal"
; ;         printVar "testFunc1_testParam1_external"
; ;         printVar "testFunc1_testParam2_internal"
; ;         printVar "testFunc1_testParam2_external"
; ;         printVar "testFunc1_totalStackInternalPushSize"
; ;         printVar "testFunc1_nonRegSaveStackPushSize"
; ;         printVar "testFunc1_regSaveString"
;         
; ;         INVOKE "testFunc1"
;         START_FUNC_DECLARATION "testFunc1"
;           FUNC_WASTEDSTACK (baseWastedStack+4)
;           
;           START_FUNC_VARS
;             FUNCVAR_DW "testWord"
;             FUNCVAR_DH "testHalf"
;             FUNCVAR_DB "testByte"
;           END_FUNC_VARS
;           
;           FUNC_SAVEREGS "ra/s0/s1/s2"
;           
;           START_FUNC_PARAMS baseWastedStack
;             FUNCPARAM_DW "testParam1"
;             FUNCPARAM_DH "testParam2"
;           END_FUNC_PARAMS
;         END_FUNC_DECLARATION
;         
; ;         PUSHREGS "ra/s0/s1/s2",20
;         STARTFUNC "testFunc1"
;         
;         lw $a0,testFunc1_testParam1_internal($sp)
;         nop
;         
;         jal testFunc2
;         nop
;         
; ;         POPREGS_AND_RET
;         ENDFUNC
;         
;       testFunc2:
;         PUSHREGS "s0",0
;         
;         POPREGS_AND_RET

;     START_FUNC_DECLARATION "init_renderScriptCurrentCharacters_vars"
;       FUNC_WASTEDSTACK baseWastedStack
;       
; ;       START_FUNC_VARS
; ;         FUNCVAR_DW "testWord"
; ;         FUNCVAR_DH "testHalf"
; ;         FUNCVAR_DB "testByte"
; ;       END_FUNC_VARS
;       
;       FUNC_SAVEREGS "ra"
;       
; ;       START_FUNC_PARAMS baseWastedStack
; ;         FUNCPARAM_DW "testParam1"
; ;         FUNCPARAM_DH "testParam2"
; ;       END_FUNC_PARAMS
;     END_FUNC_DECLARATION

  ;=======================
  ; 
  ;=======================

;     START_FUNC_DECLARATION "init_renderScriptCurrentCharacters_vars"
;       FUNC_WASTEDSTACK baseWastedStack
;       
; ;       START_FUNC_VARS
; ;         FUNCVAR_DW "testWord"
; ;         FUNCVAR_DH "testHalf"
; ;         FUNCVAR_DB "testByte"
; ;       END_FUNC_VARS
;       
;       FUNC_SAVEREGS "ra"
;       
; ;       START_FUNC_PARAMS baseWastedStack
; ;         FUNCPARAM_DW "testParam1"
; ;         FUNCPARAM_DH "testParam2"
; ;       END_FUNC_PARAMS
;     END_FUNC_DECLARATION
