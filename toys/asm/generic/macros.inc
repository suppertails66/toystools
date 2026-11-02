;========================================
; macros
;========================================

  ;=======================
  ; basic
  ;=======================
  
  .macro setVar,name,value
    .setvar (name),(value)
  .endmacro
  
  .macro addToVar,name,value
    .setvar (name),(getvar(name)+(value))
  .endmacro

  ;=======================
  ; printing
  ;=======================

  .macro printVar,name
    .notice name + " is " + getVar(name)
  .endmacro
  
  .macro printArray_step,name,index,endPos
    .if (index != endPos)
      ARRAY_GET name,index
      .notice "  " + index + ": " + retval
      printArray_step name,(index+1),endPos
    .endif
  .endmacro
  
  .macro printArray,name
    ARRAY_SIZE name
    .if (retval > 0)
      .notice "Printing array " + name
      printArray_step name,0,retval
    .endif
  .endmacro

  ;=======================
  ; string parsing
  ;=======================
  
  .macro peekStringChar,srcVarName
    setVar "retval",""
    setVar "peekStringChar_strlen",strlen(getVar(srcVarName))
    .if (peekStringChar_strlen > 0)
      setVar "retval",substr(getVar(srcVarName),0,1)
    .endif
  .endmacro
  
  .macro getStringChar,srcVarName
    setVar "retval",""
    setVar "getStringChar_strlen",strlen(getVar(srcVarName))
    .if (getStringChar_strlen > 0)
      peekStringChar srcVarName
      setVar srcVarName,(substr(getVar(srcVarName),1,(getStringChar_strlen-1)))
    .endif
  .endmacro
  
  ; TODO: could probably be done cleverly using the existing find/regex
  ; functions
  
  .macro getStringCharsUntil_step,srcVarName,dstVarName,separator
;     peekStringChar srcVarName
    getStringChar srcVarName
    .if (retval == "")
      
    .elseif (retval == separator)
      
    .else
      setVar dstVarName,(getVar(dstVarName) + retval)
      getStringCharsUntil_step srcVarName,dstVarName,separator
    .endif
  .endmacro
  
  .macro getStringCharsUntil,srcVarName,dstVarName,separator
    getStringCharsUntil_step srcVarName,dstVarName,separator
  .endmacro

  ;=======================
  ; array
  ;=======================

  .macro MAKE_ARRAY,name
    setVar "array_" + name + "_size",0
  .endmacro

  .macro ARRAY_SIZE,name
    setVar "retval",getVar("array_" + name + "_size")
  .endmacro

  .macro ARRAY_PUSH,name,value
    setVar "array_" + name + "_elem_" + getVar("array_" + name + "_size"),value
    addToVar "array_" + name + "_size",1
  .endmacro

  .macro ARRAY_POP,name
    ARRAY_SIZE name
    .undefine "array_" + name + "_elem_" + (getVar("retval")-1)
    addToVar "array_" + name + "_size",-1
  .endmacro

  .macro ARRAY_GET,name,index
    setVar "retval",getVar("array_" + name + "_elem_" + index)
  .endmacro

  .macro ARRAY_BACK,name
    ARRAY_SIZE name
;     ARRAY_GET name,(getVar("array_" + name + "_size")-1)
    ARRAY_GET name,(getVar("retval")-1)
  .endmacro
  
  .macro ARRAY_ITERATE_step,name,iteratorMacro,index,end
    .if (index != end)
      ARRAY_GET name,index
      iteratorMacro getVar("retval"),index,end
      ARRAY_ITERATE_step name,iteratorMacro,(index+1),end
    .endif
  .endmacro
  
  .macro ARRAY_ITERATE,name,iteratorMacro
    ARRAY_SIZE name
    setVar "ARRAY_ITERATE_size",getVar("retval")
    ARRAY_ITERATE_step name,iteratorMacro,0,getVar("ARRAY_ITERATE_size")
  .endmacro
  
  .macro arrayIterator_print,value,index,end
    .notice "array " + index + " contains " + value
  .endmacro
  
;   MAKE_ARRAY "testArray"
;   ARRAY_PUSH "testArray",1
;   ARRAY_PUSH "testArray",2
;   ARRAY_PUSH "testArray",3
;   ARRAY_BACK "testArray"
;   printVar "array_testArray_elem_0"
;   printVar "array_testArray_elem_1"
;   printVar "array_testArray_elem_2"
;   printVar "array_testArray_size"
;   ARRAY_BACK "testArray"
;   printVar "retval"
;   
;   printArray "testArray"
;   
;   ARRAY_POP "testArray"
;   
;   printArray "testArray"
;   
;   ARRAY_PUSH "testArray",5
;   
;   printArray "testArray"
; 
;   ARRAY_ITERATE "testArray",arrayIterator_print

  ;=======================
  ; function param stack
  ;=======================
  
  ; "why jump through all these hoops to automate making assembly functions
  ; when you could just use a C compiler that would generate better code anyway?"
  ; asks no one, because i don't hack games anybody actually cares about.
  ; regardless, the answer is "fewer moving parts".
  
  setVar "PUSHREGS_stackCount",0
  
;   .macro extractStringChar,srcVarName,dstVarName
;     setVar "extractStringChar_strlen",strlen(getVar(srcVarName))
;     .if (extractStringChar_strlen > 0)
;       setVar dstVarName,(getVar(dstVarName) + substr(getVar(srcVarName),0,1))
;       setVar srcVarName,(substr(getVar(srcVarName),1,(extractStringChar_strlen-1)))
;     .endif
;   .endmacro
  
  .macro extractRegisterNamesToArray_step,regListStrName,arrayName
    .if (strlen(getVar(regListStrName)) > 0)
      setVar "extractNextRegisterName_result",""
      getStringCharsUntil regListStrName,"extractNextRegisterName_result","/"
      ARRAY_PUSH arrayName,getVar("extractNextRegisterName_result")
      extractRegisterNamesToArray_step regListStrName,arrayName
    .endif
  .endmacro
  
  .macro extractRegisterNamesToArray,regListStrName,arrayName
    extractRegisterNamesToArray_step regListStrName,arrayName
  .endmacro
  
  .macro makeRegisterListArray,regListStr,arrayName
    setVar "makeRegisterListArray_regListStr",regListStr
    extractRegisterNamesToArray "makeRegisterListArray_regListStr",arrayName
  .endmacro
  
  .macro generateRegisterStackSave,regName,offset
    ; TODO: other registers
    .if regName == "ra"
      sw $ra,offset($sp)
    .elseif regName == "s0"
      sw $s0,offset($sp)
    .elseif regName == "s1"
      sw $s1,offset($sp)
    .elseif regName == "s2"
      sw $s2,offset($sp)
    .elseif regName == "s3"
      sw $s3,offset($sp)
    .elseif regName == "s4"
      sw $s4,offset($sp)
    .elseif regName == "s5"
      sw $s5,offset($sp)
    .elseif regName == "s6"
      sw $s6,offset($sp)
    .elseif regName == "s7"
      sw $s7,offset($sp)
    .else
      .error "Unknown register name " + regName
    .endif
  .endmacro
  
  .macro generateRegisterStackLoad,regName,offset
    ; TODO: other registers
    .if regName == "ra"
      lw $ra,offset($sp)
    .elseif regName == "s0"
      lw $s0,offset($sp)
    .elseif regName == "s1"
      lw $s1,offset($sp)
    .elseif regName == "s2"
      lw $s2,offset($sp)
    .elseif regName == "s3"
      lw $s3,offset($sp)
    .elseif regName == "s4"
      lw $s4,offset($sp)
    .elseif regName == "s5"
      lw $s5,offset($sp)
    .elseif regName == "s6"
      lw $s6,offset($sp)
    .elseif regName == "s7"
      lw $s7,offset($sp)
    .else
      .error "Unknown register name " + regName
    .endif
  .endmacro
  
  .macro generateRegPushes_step,arrayName,offset,index,end
    .if (index != end)
      ARRAY_GET arrayName,index
      generateRegisterStackSave getVar("retval"),offset
      generateRegPushes_step arrayName,(offset+4),(index+1),end
    .endif
  .endmacro
  
  .macro generateRegPushes,arrayName,offset
    ARRAY_SIZE arrayName
    setVar "generateRegPushes_size",getVar("retval")
    generateRegPushes_step arrayName,offset,0,getVar("generateRegPushes_size")
  .endmacro
  
  .macro PUSHREGS,regListStr,extraPreStackSpace
    addToVar "PUSHREGS_stackCount",1
    setVar "PUSHREGS_activeStackId",(getVar("PUSHREGS_stackCount")-1)
    setVar "PUSHREGS_activeStackName",("PUSHREGS_stack_" + PUSHREGS_activeStackId)
    setVar "PUSHREGS_extraPreStackSpace_" + PUSHREGS_activeStackId,extraPreStackSpace
    
    MAKE_ARRAY getVar("PUSHREGS_activeStackName")
;     .if (strlen(regListStr) > 0)
      makeRegisterListArray regListStr,getVar("PUSHREGS_activeStackName")
;       printVar "PUSHREGS_activeStackName"
;       printArray getVar("PUSHREGS_activeStackName")
      ARRAY_SIZE getVar("PUSHREGS_activeStackName")
;       setVar "PUSHREGS_totalStackSize_" + PUSHREGS_activeStackId,((getVar("retval")*4)+extraPostStackSpace)
      setVar "PUSHREGS_totalStackSize_" + PUSHREGS_activeStackId,((getVar("retval")*4)+extraPreStackSpace)
      
      subiu $sp,(getVar("PUSHREGS_totalStackSize_" + PUSHREGS_activeStackId))
      generateRegPushes getVar("PUSHREGS_activeStackName"),extraPreStackSpace
      
;     .endif
    
  .endmacro

  .macro generateRegPops_step,arrayName,offset,index,end
    .if (index != end)
      ARRAY_GET arrayName,index
      generateRegisterStackLoad getVar("retval"),offset
      generateRegPops_step arrayName,(offset+4),(index+1),end
    .endif
  .endmacro
  
  .macro generateRegPops,arrayName,offset
    ARRAY_SIZE arrayName
    setVar "generateRegPops_size",getVar("retval")
    generateRegPops_step arrayName,offset,0,getVar("generateRegPops_size")
  .endmacro
  
  .macro POPREGS_AND_RET
    setVar "PUSHREGS_activeStackId",(getVar("PUSHREGS_stackCount")-1)
    setVar "PUSHREGS_activeStackName",("PUSHREGS_stack_" + PUSHREGS_activeStackId)
    
;     ARRAY_SIZE getVar("PUSHREGS_activeStackName")
;     setVar "POPREGS_RET_arraySize",getVar("retval")
    
    ; pop all regs
;     generateRegPops_step getVar("PUSHREGS_activeStackName"),0,0,(getVar("POPREGS_RET_arraySize")-1)
    
    ; special case: if the only param saved is ra, we can't have the "jr $ra"
    ; immediate follow it due to load delay...i think?
    
    ARRAY_SIZE getVar("PUSHREGS_activeStackName")
    .if (getVar("retval") == 1)
      ARRAY_GET getVar("PUSHREGS_activeStackName"),0
      .if (getVar("retval") == "ra")
        nop
      .endif
    .endif
    
    generateRegPops getVar("PUSHREGS_activeStackName"),getVar("PUSHREGS_extraPreStackSpace_" + PUSHREGS_activeStackId)
    
    ; generate return sequence
    jr $ra
    addiu $sp,(getVar("PUSHREGS_totalStackSize_" + PUSHREGS_activeStackId))
    
    ; pop last reg
;     generateRegPops_step getVar("PUSHREGS_activeStackName"), \
;       (getVar("POPREGS_RET_arraySize")-1)*4, \
;       (getVar("POPREGS_RET_arraySize")-1), \
;       getVar("POPREGS_RET_arraySize")
    
    addToVar "PUSHREGS_stackCount",(-1)
  .endmacro

  ;=======================
  ; struct defines
  ;=======================
  
  .macro START_STRUCT,PARAM_structName
;     STRUCT_currentName equ PARAM_structName
;     STRUCT_currentPos equ 0
    setVar "STRUCT_currentName",PARAM_structName
    setVar "STRUCT_currentPos",0
  .endmacro
  
  .macro STRUCT_ADDFIELD,PARAM_fieldName,size
    setVar (getVar("STRUCT_currentName") + "_" + PARAM_fieldName),\
           getVar("STRUCT_currentPos")
    addToVar "STRUCT_currentPos",size
  .endmacro
  
  .macro STRUCT_DW,PARAM_fieldName
    STRUCT_ADDFIELD PARAM_fieldName,4
  .endmacro
  
  .macro STRUCT_DH,PARAM_fieldName
    STRUCT_ADDFIELD PARAM_fieldName,2
  .endmacro
  
  .macro STRUCT_DB,PARAM_fieldName
;     setVar (getVar("STRUCT_currentName") + "_" + PARAM_fieldName),\
;            getVar("STRUCT_currentPos")
;     addToVar "STRUCT_currentPos",1
    STRUCT_ADDFIELD PARAM_fieldName,1
  .endmacro
  
  .macro STRUCT_SETPOS,offset
    setVar "STRUCT_currentPos",offset
  .endmacro
  
  .macro END_STRUCT
    setVar "sizeof_" + getVar("STRUCT_currentName"),\
           getVar("STRUCT_currentPos")
    .undefine "STRUCT_currentName"
  .endmacro
  
;   START_STRUCT "struct_test"
;     ADD_STRUCT_BYTE "testByte1"
;     ADD_STRUCT_BYTE "testByte2"
;   END_STRUCT
;   
;   .notice getVar("struct_test_testByte1")
;   .notice getVar("struct_test_testByte2")
;   .notice "struct_test_testByte2 is " + struct_test_testByte2
;   
;   .if vardefined("struct_test_testByte1")
;     .notice "defined 2"
;   .endif
  
;   .notice "test: " + struct_test_testByte1
  
;   setVar "testVar",0
;   .notice "testVar is " + getVar("testVar")
;   addToVar "testVar",1
;   .notice "testVar is " + getVar("testVar")
;   addToVar "testVar",2
;   .notice "testVar is " + getVar("testVar")
  

;   .expfunc increment(value),(value+1)
;   
;   testVal equ 1
;   .notice "testVal is " + testVal
;   testVal equ (testVal+1)
;   .notice "testVal is " + testVal
;   testVal equ increment(testVal)
;   .notice "testVal is " + testVal
;   
;   .macro testMacro,param
;     testVal equ increment(testVal)
;     otherTest equ param
;     .notice "testMacro: testVal is " + testVal
;     .notice "testMacro: otherTest is " + otherTest
;   .endmacro
;   
;   testMacro 1
;   testMacro 2
  
;   .macro testMacro,param
; ;     .notice "testMacro1: testVar is " + getvar("testVar")
;     .setvar "testVar",(getvar("testVar")+param)
; ;     .notice "testMacro2: testVar is " + getvar("testVar")
;   .endmacro
;   
;   .setvar "testVar",1
;   .notice "testVar is " + getvar("testVar")
;   .setvar "testVar",2
;   .notice "testVar is " + getvar("testVar")
;   
;   .notice "testVar is " + getvar("testVar")
;   testMacro 1
;   .notice "testVar is " + getvar("testVar")
;   testMacro 2
;   .notice "testVar is " + getvar("testVar")
;   testMacro 3
;   .notice "testVar is " + getvar("testVar")
;   
;   .setvar "test" + "Var",1
;   .notice "final: testVar is " + getvar("testVar")
  
;   .macro makeNumberedVar,num,val
;     .setvar "makeNumberedVar_" + num,(val)
;   .endmacro
;   
;   makeNumberedVar 1,2
;   makeNumberedVar 2,4
;   makeNumberedVar 3,6
;   
;   .notice "makeNumberedVar_1 is " + getvar("makeNumberedVar_1")
;   .notice "makeNumberedVar_2 is " + getvar("makeNumberedVar_2")
;   .notice "makeNumberedVar_3 is " + getvar("makeNumberedVar_3")
  
;   testMacro 2
;   .notice "testVar is " + getvar("testVar")
  
;   .setvar "testVar",(getvar("testVar")+1)
  
;   .ifdef testString
;     .notice "here1"
;   .endif
;   
;   testString equ "test"
;   .notice "testString is " + testString
;   
;   .ifdef testString
;     .notice "here2"
;   .endif
  
;   testString equ "test2"
;   .notice "testString is now " + testString
  
;   testCounter equ 0
;   testCounter_name equ "testCounter"
;   .macro testMacro
;     .notice "testMacro: testCounter is " + testCounter
;     testCounter equ increment(testCounter)
;     .notice "testMacro: testCounter is now " + testCounter
;   .endmacro
;   
;   .notice "testCounter is " + testCounter
;   testMacro
;   .notice "testCounter is now " + testCounter

  ;=======================
  ; function declarations
  ;=======================

  .macro START_FUNC_DECLARATION,name
    setVar "FUNCDEC_activeFuncName",name
    
    ; save names of parameters other macros will be working with to reduce
    ; subsequent use of getVar()
    setVar "FUNCDEC_varname_activeFunc",getVar("FUNCDEC_activeFuncName")
    
    setVar "FUNCDEC_varname_wastedStackSize",getVar("FUNCDEC_varname_activeFunc") + "_wastedStackSize"
    ; init
    setVar getVar("FUNCDEC_varname_wastedStackSize"),0
    
    setVar "FUNCDEC_varname_varsStackBase",getVar("FUNCDEC_activeFuncName") + "_varsStackNase"
    setVar "FUNCDEC_varname_varsStackEnd",getVar("FUNCDEC_activeFuncName") + "_varsStackEnd"
    setVar "FUNCDEC_varname_varsStackSize",getVar("FUNCDEC_activeFuncName") + "_varsStackSize"
    ; init
    setVar getVar("FUNCDEC_varname_varsStackBase"),0
    setVar getVar("FUNCDEC_varname_varsStackEnd"),0
    setVar getVar("FUNCDEC_varname_varsStackSize"),0
    
    setVar "FUNCDEC_varname_regSaveString",getVar("FUNCDEC_activeFuncName") + "_regSaveString"
    setVar "FUNCDEC_varname_savedRegsBase",getVar("FUNCDEC_activeFuncName") + "_savedRegsBase"
    setVar "FUNCDEC_varname_savedRegsEnd",getVar("FUNCDEC_activeFuncName") + "_savedRegsEnd"
    setVar "FUNCDEC_varname_savedRegsSize",getVar("FUNCDEC_activeFuncName") + "_savedRegsSize"
    ; init
    setVar getVar("FUNCDEC_varname_regSaveString"),""
    setVar getVar("FUNCDEC_varname_savedRegsBase"),0
    setVar getVar("FUNCDEC_varname_savedRegsEnd"),0
    setVar getVar("FUNCDEC_varname_savedRegsSize"),0
    
    setVar "FUNCDEC_varname_paramsStackBase",getVar("FUNCDEC_activeFuncName") + "_paramsStackBase"
    setVar "FUNCDEC_varname_paramsStackEnd",getVar("FUNCDEC_activeFuncName") + "_paramsStackEnd"
    setVar "FUNCDEC_varname_paramsStackSize",getVar("FUNCDEC_activeFuncName") + "_paramsStackSize"
    setVar "FUNCDEC_varname_externalParamStartOffset",getVar("FUNCDEC_activeFuncName") + "_externalParamStartOffset"
    ; init
    setVar getVar("FUNCDEC_varname_paramsStackBase"),0
    setVar getVar("FUNCDEC_varname_paramsStackEnd"),0
    setVar getVar("FUNCDEC_varname_paramsStackSize"),0
    setVar getVar("FUNCDEC_varname_externalParamStartOffset"),0
    
    setVar "FUNCDEC_varname_totalStackInternalPushSize",getVar("FUNCDEC_activeFuncName") + "_totalStackInternalPushSize"
    setVar "FUNCDEC_varname_nonRegSaveStackPushSize",getVar("FUNCDEC_activeFuncName") + "_nonRegSaveStackPushSize"
    ; init
    setVar getVar("FUNCDEC_varname_totalStackInternalPushSize"),0
    setVar getVar("FUNCDEC_varname_nonRegSaveStackPushSize"),0
    
  .endmacro

  .macro END_FUNC_DECLARATION
    setVar getVar("FUNCDEC_varname_totalStackInternalPushSize"), \
      getPVar("FUNCDEC_varname_wastedStackSize") + getPVar("FUNCDEC_varname_varsStackSize") + getPVar("FUNCDEC_varname_savedRegsSize")
    setVar getVar("FUNCDEC_varname_nonRegSaveStackPushSize"), \
      getPVar("FUNCDEC_varname_wastedStackSize") + getPVar("FUNCDEC_varname_varsStackSize")
      
    .undefine "FUNCDEC_activeFuncName"
  .endmacro
  
  ;=====
  ; wasted stack
  ;=====

;   .macro FUNCDEC_getActiveVars
;     setVar "FUNCDEC_varname_activeFunc",getVar("FUNCDEC_activeFuncName")
;     setVar "FUNCDEC_varname_wastedStackSize",getVar("FUNCDEC_varname_activeFunc") + "_wastedStackSize"
;   .endmacro

  .macro FUNC_WASTEDSTACK,size
;     setVar "FUNC_WASTEDSTACK_test",getVar("FUNCDEC_activeFuncName") + "_wastedStackSize"
;     setVar getVar("FUNC_WASTEDSTACK_test"),size
;     setVar getVar(getVar("FUNCDEC_activeFuncName") + "_wastedStackSize"),size
;     FUNCDEC_getActiveVars
    setVar getVar("FUNCDEC_varname_wastedStackSize"),size
  .endmacro
  
  ;=====
  ; local variables
  ;=====

  .macro START_FUNC_VARS
    addToVar getVar("FUNCDEC_varname_varsStackBase"), \
      getPVar("FUNCDEC_varname_wastedStackSize")
;     addToVar getVar("FUNCDEC_varname_varsStackEnd"), \
;       getPVar("FUNCDEC_varname_wastedStackSize")
    setVar getVar("FUNCDEC_varname_varsStackEnd"), \
      getPVar("FUNCDEC_varname_varsStackBase")
  .endmacro

  .macro END_FUNC_VARS
;     setVar getVar("FUNCDEC_varname_varsStackBase"),(((getVar("FUNCDEC_varname_varsStackBase")+3)/4)*4)
;     setVar getVar("FUNCDEC_varname_varsStackEnd"), \
;       roundToWordBound(getVar("FUNCDEC_varname_varsStackEnd"))
    setVar getVar("FUNCDEC_varname_varsStackEnd"), \
      roundToWordBound(getPVar("FUNCDEC_varname_varsStackEnd"))
    setVar getVar("FUNCDEC_varname_varsStackSize"), \
      (getPVar("FUNCDEC_varname_varsStackEnd") - getPVar("FUNCDEC_varname_varsStackBase"))
  .endmacro

  .macro FUNCVAR,name,size
    setVar (getVar("FUNCDEC_varname_activeFunc") + "_" + name), \
      getVar(getVar("FUNCDEC_varname_varsStackEnd"))
;     setVar getVar("FUNCDEC_varname_varsStackEnd"), \
;       (getVar(getVar("FUNCDEC_varname_varsStackEnd"))+size)
    addToVar getVar("FUNCDEC_varname_varsStackEnd"),size
  .endmacro

  .macro FUNCVAR_DW,name
;     setVar (getVar("FUNCDEC_varname_activeFunc") + "_" + name), \
;       getVar("FUNCDEC_varname_varsStackEnd")
    FUNCVAR name,4
  .endmacro

  .macro FUNCVAR_DH,name
    FUNCVAR name,2
  .endmacro

  .macro FUNCVAR_DB,name
    FUNCVAR name,1
  .endmacro
  
  ;=====
  ; saved registers
  ;=====

  .macro FUNC_SAVEREGS,regListStr
    addToVar getVar("FUNCDEC_varname_savedRegsBase"), \
      (getPVar("FUNCDEC_varname_wastedStackSize") + getPVar("FUNCDEC_varname_varsStackBase"))
    
    setVar getVar("FUNCDEC_varname_regSaveString"), regListStr
    
    ; pre-evaluate register list string to determine total register count
    MAKE_ARRAY "FUNC_SAVEREGS_regListArray"
    makeRegisterListArray regListStr,"FUNC_SAVEREGS_regListArray"
    ARRAY_SIZE "FUNC_SAVEREGS_regListArray"
    setVar getVar("FUNCDEC_varname_savedRegsSize"), \
      (getVar("retval") * 4)
    
    setVar getVar("FUNCDEC_varname_savedRegsEnd"), \
      (getPVar("FUNCDEC_varname_savedRegsBase") + getPVar("FUNCDEC_varname_savedRegsSize"))
  .endmacro
  
  ;=====
  ; stack-passed parameters
  ;=====

  .macro START_FUNC_PARAMS,externalParamStartOffset
    setVar getVar("FUNCDEC_varname_externalParamStartOffset"), \
      externalParamStartOffset
    
    addToVar getVar("FUNCDEC_varname_paramsStackBase"), \
      (getPVar("FUNCDEC_varname_wastedStackSize") + getPVar("FUNCDEC_varname_varsStackSize") + getPVar("FUNCDEC_varname_savedRegsSize") + externalParamStartOffset)
    setVar getVar("FUNCDEC_varname_paramsStackEnd"), \
      getPVar("FUNCDEC_varname_paramsStackBase")
  .endmacro

  .macro START_FUNC_PARAMS_DEFAULT
    ; NOTE: hardcoded and software-dependent?
    START_FUNC_PARAMS 16
  .endmacro

  .macro END_FUNC_PARAMS
    setVar getVar("FUNCDEC_varname_paramsStackEnd"), \
      roundToWordBound(getPVar("FUNCDEC_varname_paramsStackEnd"))
    setVar getVar("FUNCDEC_varname_paramsStackSize"), \
      (getPVar("FUNCDEC_varname_paramsStackEnd") - getPVar("FUNCDEC_varname_paramsStackBase"))
  .endmacro

  .macro FUNCPARAM,name,size
    setVar (getVar("FUNCDEC_varname_activeFunc") + "_" + name + "_internal"), \
      getPVar("FUNCDEC_varname_paramsStackEnd")
    setVar (getVar("FUNCDEC_varname_activeFunc") + "_" + name + "_external"), \
      getPVar("FUNCDEC_varname_externalParamStartOffset") + (getPVar("FUNCDEC_varname_paramsStackEnd") - getPVar("FUNCDEC_varname_paramsStackBase"))
    addToVar getVar("FUNCDEC_varname_paramsStackEnd"),size
  .endmacro

  .macro FUNCPARAM_DW,name
    FUNCPARAM name,4
  .endmacro

  .macro FUNCPARAM_DH,name
    FUNCPARAM name,2
  .endmacro

  .macro FUNCPARAM_DB,name
    FUNCPARAM name,1
  .endmacro

  ;=======================
  ; function start/end
  ;=======================
  
  .macro STARTFUNC,name
;     setVar "STARTFUNC_activeFuncName",name
    
    setVar "STARTFUNC_activeFuncRegSaveSize",getVar(name + "_savedRegsSize")
    setVar "STARTFUNC_nonRegSaveStackPushSize",getVar(name + "_nonRegSaveStackPushSize")
;     setVar "STARTFUNC_activeFuncPushSize",getVar(name + "_totalStackInternalPushSize")
;     .if (getVar("STARTFUNC_activeFuncPushSize") > 0)
    .if (getVar("STARTFUNC_activeFuncRegSaveSize") > 0)
      PUSHREGS getVar(name + "_regSaveString"), \
        getVar("STARTFUNC_nonRegSaveStackPushSize")
    .else
      .if (getVar("STARTFUNC_nonRegSaveStackPushSize") > 0)
        subiu $sp,getVar("STARTFUNC_nonRegSaveStackPushSize")
      .endif
    .endif
    
  .endmacro
  
  .macro ENDFUNC
    .if (getVar("STARTFUNC_activeFuncRegSaveSize") > 0)
      POPREGS_AND_RET
    .else
      .if (getVar("STARTFUNC_nonRegSaveStackPushSize") > 0)
        jr $ra
        addiu $sp,getVar("STARTFUNC_nonRegSaveStackPushSize")
      .endif
    .endif
    
  .endmacro
