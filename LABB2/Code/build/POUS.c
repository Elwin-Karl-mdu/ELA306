void LOGGER_init__(LOGGER *data__, BOOL retain) {
  __INIT_VAR(data__->EN,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->ENO,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->TRIG,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->MSG,__STRING_LITERAL(0,""),retain)
  __INIT_VAR(data__->LEVEL,LOGLEVEL__INFO,retain)
  __INIT_VAR(data__->TRIG0,__BOOL_LITERAL(FALSE),retain)
}

// Code part
void LOGGER_body__(LOGGER *data__) {
  // Control execution
  if (!__GET_VAR(data__->EN)) {
    __SET_VAR(data__->,ENO,,__BOOL_LITERAL(FALSE));
    return;
  }
  else {
    __SET_VAR(data__->,ENO,,__BOOL_LITERAL(TRUE));
  }
  // Initialise TEMP variables

  if ((__GET_VAR(data__->TRIG,) && !(__GET_VAR(data__->TRIG0,)))) {
    #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
    #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

   LogMessage(GetFbVar(LEVEL),(char*)GetFbVar(MSG, .body),GetFbVar(MSG, .len));
  
    #undef GetFbVar
    #undef SetFbVar
;
  };
  __SET_VAR(data__->,TRIG0,,__GET_VAR(data__->TRIG,));

  goto __end;

__end:
  return;
} // LOGGER_body__() 





static inline UINT __PROGRAM2_MOVE__UINT__UINT1(BOOL EN,
  UINT IN,
  PROGRAM2 *data__)
{
  UINT __res;
  BOOL __TMP_ENO = __GET_VAR(data__->_TMP_MOVE5_ENO,);
  __res = MOVE__UINT__UINT(EN,
    &__TMP_ENO,
    IN);
  __SET_VAR(,data__->_TMP_MOVE5_ENO,,__TMP_ENO);
  return __res;
}

void PROGRAM2_init__(PROGRAM2 *data__, BOOL retain) {
  __INIT_LOCATED(BOOL,__QX0_0,data__->RELA,retain)
  __INIT_LOCATED_VALUE(data__->RELA,__BOOL_LITERAL(TRUE))
  __INIT_LOCATED(BOOL,__QX0_3,data__->SAMPLECHECK,retain)
  __INIT_LOCATED_VALUE(data__->SAMPLECHECK,__BOOL_LITERAL(TRUE))
  __INIT_LOCATED(UINT,__IW1,data__->PTM,retain)
  __INIT_LOCATED_VALUE(data__->PTM,0)
  __INIT_LOCATED(UINT,__IW2,data__->LDR,retain)
  __INIT_LOCATED_VALUE(data__->LDR,0)
  __INIT_VAR(data__->LDRSAVED,200,retain)
  __INIT_VAR(data__->ZERO,0,retain)
  __INIT_VAR(data__->SYSTEMFAIL,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->SAMPLE,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->SAMPLINGTIME,__time_to_timespec(1, 0, 5, 0, 0, 0),retain)
  TON_init__(&data__->TON0,retain);
  __INIT_VAR(data__->LDRCOMPARE,20000,retain)
  __INIT_VAR(data__->PTMCOMPARELOW,20000,retain)
  __INIT_VAR(data__->PTMCOMPAREHIGH,40000,retain)
  __INIT_VAR(data__->LDRRESULT,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->PTMRESULTLOW,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->PTMRESULTMIDDLE,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->PTMRESULTHIGH,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->PTMFAIL,__BOOL_LITERAL(FALSE),retain)
  TON_init__(&data__->TON1,retain);
  __INIT_VAR(data__->DELAY,__time_to_timespec(1, 500, 0, 0, 0, 0),retain)
  __INIT_VAR(data__->HUNDRED,100,retain)
  __INIT_VAR(data__->_TMP_MOVE5_ENO,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->_TMP_MOVE5_OUT,0,retain)
  __INIT_VAR(data__->_TMP_GE16_OUT,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->_TMP_LT1_OUT,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->_TMP_GT20_OUT,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->_TMP_LE21_OUT,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->_TMP_LT82_OUT,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->_TMP_EQ61_OUT,__BOOL_LITERAL(FALSE),retain)
}

// Code part
void PROGRAM2_body__(PROGRAM2 *data__) {
  // Initialise TEMP variables

  __SET_VAR(data__->,_TMP_MOVE5_OUT,,__PROGRAM2_MOVE__UINT__UINT1(
    (BOOL)__GET_VAR(data__->SAMPLE,),
    (UINT)__GET_LOCATED(data__->LDR,),
    data__));
  if (__GET_VAR(data__->_TMP_MOVE5_ENO,)) {
    __SET_VAR(data__->,LDRSAVED,,__GET_VAR(data__->_TMP_MOVE5_OUT,));
  };
  __SET_VAR(data__->TON0.,IN,,!(__GET_VAR(data__->SAMPLE,)));
  __SET_VAR(data__->TON0.,PT,,__GET_VAR(data__->SAMPLINGTIME,));
  TON_body__(&data__->TON0);
  __SET_VAR(data__->,SAMPLE,,__GET_VAR(data__->TON0.Q,));
  __SET_VAR(data__->,_TMP_GE16_OUT,,GE__BOOL__UINT(
    (BOOL)__BOOL_LITERAL(TRUE),
    NULL,
    (UINT)2,
    (UINT)__GET_VAR(data__->LDRSAVED,),
    (UINT)__GET_VAR(data__->LDRCOMPARE,)));
  if (__GET_VAR(data__->_TMP_GE16_OUT,)) {
    __SET_VAR(data__->,LDRRESULT,,__BOOL_LITERAL(FALSE));
  };
  __SET_VAR(data__->,_TMP_LT1_OUT,,LT__BOOL__UINT(
    (BOOL)__BOOL_LITERAL(TRUE),
    NULL,
    (UINT)2,
    (UINT)__GET_VAR(data__->LDRSAVED,),
    (UINT)__GET_VAR(data__->LDRCOMPARE,)));
  if (__GET_VAR(data__->_TMP_LT1_OUT,)) {
    __SET_VAR(data__->,LDRRESULT,,__BOOL_LITERAL(TRUE));
  };
  __SET_VAR(data__->,PTMRESULTMIDDLE,,((!(__GET_VAR(data__->PTMRESULTLOW,)) && !(__GET_VAR(data__->PTMRESULTHIGH,))) && !(__GET_VAR(data__->PTMFAIL,))));
  __SET_VAR(data__->,_TMP_GT20_OUT,,GT__BOOL__UINT(
    (BOOL)__BOOL_LITERAL(TRUE),
    NULL,
    (UINT)2,
    (UINT)__GET_LOCATED(data__->PTM,),
    (UINT)__GET_VAR(data__->PTMCOMPAREHIGH,)));
  __SET_VAR(data__->,PTMRESULTHIGH,,(!(__GET_VAR(data__->PTMFAIL,)) && __GET_VAR(data__->_TMP_GT20_OUT,)));
  __SET_VAR(data__->,_TMP_LE21_OUT,,LE__BOOL__UINT(
    (BOOL)__BOOL_LITERAL(TRUE),
    NULL,
    (UINT)2,
    (UINT)__GET_LOCATED(data__->PTM,),
    (UINT)__GET_VAR(data__->PTMCOMPARELOW,)));
  __SET_VAR(data__->,PTMRESULTLOW,,(!(__GET_VAR(data__->PTMFAIL,)) && __GET_VAR(data__->_TMP_LE21_OUT,)));
  __SET_VAR(data__->,_TMP_LT82_OUT,,LT__BOOL__UINT(
    (BOOL)__BOOL_LITERAL(TRUE),
    NULL,
    (UINT)2,
    (UINT)__GET_VAR(data__->LDRSAVED,),
    (UINT)__GET_VAR(data__->HUNDRED,)));
  if (__GET_VAR(data__->_TMP_LT82_OUT,)) {
    __SET_VAR(data__->,SYSTEMFAIL,,__BOOL_LITERAL(TRUE));
  };
  __SET_VAR(data__->TON1.,IN,,((__GET_VAR(data__->PTMRESULTLOW,) && !(__GET_VAR(data__->LDRRESULT,))) && !(__GET_VAR(data__->SYSTEMFAIL,))));
  __SET_VAR(data__->TON1.,PT,,__GET_VAR(data__->DELAY,));
  TON_body__(&data__->TON1);
  if (__GET_VAR(data__->TON1.Q,)) {
    __SET_VAR(data__->,SYSTEMFAIL,,__BOOL_LITERAL(TRUE));
  };
  if (((__GET_VAR(data__->PTMRESULTMIDDLE,) && !(__GET_VAR(data__->LDRRESULT,))) && !(__GET_VAR(data__->SYSTEMFAIL,)))) {
    __SET_LOCATED(data__->,RELA,,__BOOL_LITERAL(FALSE));
  };
  if (((__GET_VAR(data__->PTMRESULTHIGH,) && !(__GET_VAR(data__->LDRRESULT,))) && !(__GET_VAR(data__->SYSTEMFAIL,)))) {
    __SET_LOCATED(data__->,RELA,,__BOOL_LITERAL(FALSE));
  };
  if (((__GET_VAR(data__->PTMRESULTLOW,) && __GET_VAR(data__->LDRRESULT,)) && !(__GET_VAR(data__->SYSTEMFAIL,)))) {
    __SET_LOCATED(data__->,RELA,,__BOOL_LITERAL(FALSE));
  };
  if (((__GET_VAR(data__->PTMRESULTMIDDLE,) && __GET_VAR(data__->LDRRESULT,)) && !(__GET_VAR(data__->SYSTEMFAIL,)))) {
    __SET_LOCATED(data__->,RELA,,__BOOL_LITERAL(FALSE));
  };
  if (((__GET_VAR(data__->PTMRESULTHIGH,) && __GET_VAR(data__->LDRRESULT,)) && !(__GET_VAR(data__->SYSTEMFAIL,)))) {
    __SET_LOCATED(data__->,RELA,,__BOOL_LITERAL(TRUE));
  };
  __SET_VAR(data__->,_TMP_EQ61_OUT,,EQ__BOOL__UINT(
    (BOOL)__BOOL_LITERAL(TRUE),
    NULL,
    (UINT)2,
    (UINT)__GET_LOCATED(data__->PTM,),
    (UINT)__GET_VAR(data__->ZERO,)));
  __SET_VAR(data__->,PTMFAIL,,__GET_VAR(data__->_TMP_EQ61_OUT,));
  if (((__GET_VAR(data__->PTMFAIL,) && __GET_VAR(data__->LDRRESULT,)) && !(__GET_VAR(data__->SYSTEMFAIL,)))) {
    __SET_LOCATED(data__->,RELA,,__BOOL_LITERAL(TRUE));
  };
  if (((__GET_VAR(data__->PTMFAIL,) && !(__GET_VAR(data__->LDRRESULT,))) && !(__GET_VAR(data__->SYSTEMFAIL,)))) {
    __SET_LOCATED(data__->,RELA,,__BOOL_LITERAL(TRUE));
  };
  __SET_LOCATED(data__->,SAMPLECHECK,,__GET_VAR(data__->TON0.Q,));
  if (__GET_VAR(data__->SYSTEMFAIL,)) {
    __SET_LOCATED(data__->,RELA,,__BOOL_LITERAL(TRUE));
  };

  goto __end;

__end:
  return;
} // PROGRAM2_body__() 





