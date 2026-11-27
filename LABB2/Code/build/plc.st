TYPE
  LOGLEVEL : (CRITICAL, WARNING, INFO, DEBUG) := INFO;
END_TYPE

FUNCTION_BLOCK LOGGER
  VAR_INPUT
    TRIG : BOOL;
    MSG : STRING;
    LEVEL : LOGLEVEL := INFO;
  END_VAR
  VAR
    TRIG0 : BOOL;
  END_VAR

  IF TRIG AND NOT TRIG0 THEN
  {{
   LogMessage(GetFbVar(LEVEL),(char*)GetFbVar(MSG, .body),GetFbVar(MSG, .len));
  }}
  END_IF;
  TRIG0:=TRIG;
END_FUNCTION_BLOCK


PROGRAM program2
  VAR
    Rela AT %QX0.0 : BOOL := TRUE;
    SampleCheck AT %QX0.3 : BOOL := TRUE;
    PTM AT %IW1 : UINT;
    LDR AT %IW2 : UINT;
  END_VAR
  VAR
    LDRSaved : UINT := 200;
    ZERO : UINT := 0;
    SystemFail : BOOL := FALSE;
    Sample : BOOL := FALSE;
    SamplingTime : TIME := T#5s;
    TON0 : TON;
    LDRCompare : UINT := 20000;
    PTMCompareLow : UINT := 20000;
    PTMCompareHigh : UINT := 40000;
    LDRResult : BOOL;
    PTMResultLow : BOOL;
    PTMResultMiddle : BOOL;
    PTMResultHigh : BOOL;
    PTMFail : BOOL := FALSE;
    TON1 : TON;
    Delay : TIME := T#500ms;
    HUNDRED : UINT := 100;
    _TMP_MOVE5_ENO : BOOL;
    _TMP_MOVE5_OUT : UINT;
    _TMP_GE16_OUT : BOOL;
    _TMP_LT1_OUT : BOOL;
    _TMP_GT20_OUT : BOOL;
    _TMP_LE21_OUT : BOOL;
    _TMP_LT82_OUT : BOOL;
    _TMP_EQ61_OUT : BOOL;
  END_VAR

  _TMP_MOVE5_OUT := MOVE(EN := Sample, IN := LDR, ENO => _TMP_MOVE5_ENO);
  IF _TMP_MOVE5_ENO THEN
      LDRSaved := _TMP_MOVE5_OUT;
  END_IF;
  TON0(IN := NOT(Sample), PT := SamplingTime);
  Sample := TON0.Q;
  _TMP_GE16_OUT := GE(LDRSaved, LDRCompare);
  IF _TMP_GE16_OUT THEN
    LDRResult := FALSE; (*reset*)
  END_IF;
  _TMP_LT1_OUT := LT(LDRSaved, LDRCompare);
  IF _TMP_LT1_OUT THEN
    LDRResult := TRUE; (*set*)
  END_IF;
  PTMResultMiddle := NOT(PTMResultLow) AND NOT(PTMResultHigh) AND NOT(PTMFail);
  _TMP_GT20_OUT := GT(PTM, PTMCompareHigh);
  PTMResultHigh := NOT(PTMFail) AND _TMP_GT20_OUT;
  _TMP_LE21_OUT := LE(PTM, PTMCompareLow);
  PTMResultLow := NOT(PTMFail) AND _TMP_LE21_OUT;
  _TMP_LT82_OUT := LT(LDRSaved, HUNDRED);
  IF _TMP_LT82_OUT THEN
    SystemFail := TRUE; (*set*)
  END_IF;
  TON1(IN := PTMResultLow AND NOT(LDRResult) AND NOT(SystemFail), PT := Delay);
  IF TON1.Q THEN
    SystemFail := TRUE; (*set*)
  END_IF;
  IF PTMResultMiddle AND NOT(LDRResult) AND NOT(SystemFail) THEN
    Rela := FALSE; (*reset*)
  END_IF;
  IF PTMResultHigh AND NOT(LDRResult) AND NOT(SystemFail) THEN
    Rela := FALSE; (*reset*)
  END_IF;
  IF PTMResultLow AND LDRResult AND NOT(SystemFail) THEN
    Rela := FALSE; (*reset*)
  END_IF;
  IF PTMResultMiddle AND LDRResult AND NOT(SystemFail) THEN
    Rela := FALSE; (*reset*)
  END_IF;
  IF PTMResultHigh AND LDRResult AND NOT(SystemFail) THEN
    Rela := TRUE; (*set*)
  END_IF;
  _TMP_EQ61_OUT := EQ(PTM, ZERO);
  PTMFail := _TMP_EQ61_OUT;
  IF PTMFail AND LDRResult AND NOT(SystemFail) THEN
    Rela := TRUE; (*set*)
  END_IF;
  IF PTMFail AND NOT(LDRResult) AND NOT(SystemFail) THEN
    Rela := TRUE; (*set*)
  END_IF;
  SampleCheck := TON0.Q;
  IF SystemFail THEN
    Rela := TRUE; (*set*)
  END_IF;
END_PROGRAM


CONFIGURATION Config0

  RESOURCE Res0 ON PLC
    TASK task0(INTERVAL := T#50ms,PRIORITY := 0);
    PROGRAM instance0 WITH task0 : program2;
  END_RESOURCE
END_CONFIGURATION
