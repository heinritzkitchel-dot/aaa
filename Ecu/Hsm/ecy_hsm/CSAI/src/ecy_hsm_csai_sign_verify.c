/* Int Hint : File from cycurHSM at : cycurhsm\hsm_common\csai\src\csai_sign.c*/
/* $Id$ */
/**
 * @file
 ***********************************************************************************************
 * @brief CSAI Sign implementation file
 ***********************************************************************************************
 * @copyright                     Copyright (c) 2014 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/
#if !defined(GUAM)
#include "ecy_hsm_general_pubcfg.h"
#endif
#include "ecy_hsm_csai_sign.h"
#include "ecy_hsm_applet_sign_generate.h"
#include "ecy_hsm_applet_sign_verify.h"
#include "ecy_hsm_applet_manager.h"
/* PRQA S 1503 2 */ /*Deviation: rule_2.1_1503_CSAI */
ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SignVerifyStart( ecy_hsm_Csai_SessionHandleT hSession,
                                ecy_hsm_Csai_SignatureSchemeT scheme,
                                ecy_hsm_Csai_KeyHandleT hKey,
                                ecy_hsm_Csai_JobPriorityT priority,
                                const uint8 msg[],
                                uint32 msgLength,
                                ecy_hsm_Csai_JobHandleT *phJob )
{
    /* Initialization */
    Applet_SignVerifyParamT paramBlock;
    Applet_ReturnTypeT result;
    /* PRQA S 0759 1 */ /* <Deviation: usage of union is appropriate here */
    Applet_FunctionT appletFunc = APPFUNC_ID(APPLET_ID_SIGN_VERIFY, APPLET_SIGN_VERIFY_STATE_INIT);

    CSAI_PARAM_UNUSED(priority);
    /* Parameter update */
    paramBlock.scheme = scheme;
    /* PRQA S 2983 5 */ /* <Deviation: rule_2.2_2983 */
    paramBlock.hKey = hKey;
    paramBlock.msg = msg;
    paramBlock.msgLength = msgLength;
    paramBlock.pSign = NULL_PTR;                /* default initialization in context of ffi */
    paramBlock.pResultFlag = NULL_PTR;          /* default initialization in context of ffi */

    ecy_hsm_AddDiagnosticStopwatch('S');
	
    /* @deprecated: Only required for backwards compatibility. Applet is already restricted to background prio. */
    result = Applet_Function( hSession
                              , ecy_hsm_CSAI_PRIO_BACKGROUND        /* force background prio for RSA operations */
                              , appletFunc
                              , sizeof(paramBlock)
                              , &paramBlock
                            );
    // update given job handle
    if(phJob != NULL_PTR)
    {
        *phJob = hSession;
    }

    return  CSAI_ERR(result.stError);
}

/* PRQA S 1503 2 */ /*Deviation: rule_2.1_1503_CSAI */
ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SignVerifyUpdate( ecy_hsm_Csai_JobHandleT hJob,
                                 const uint8 chunk[],
                                 uint32 length)
{
    /* Initialization */
    Applet_ReturnTypeT result;
    /* PRQA S 0759 1 */ /* <Deviation: usage of union is appropriate here */
    Applet_FunctionT appletFunc = APPFUNC_ID(APPLET_ID_SIGN_VERIFY, APPLET_SIGN_VERIFY_STATE_UPDATE);
    Applet_SignVerifyParamT paramBlock;

    /* Parameter update */
    /* PRQA S 2983 4 */ /* <Deviation: rule_2.2_2983 */
    paramBlock.msg = chunk;
    paramBlock.msgLength = length;
    paramBlock.pSign = NULL_PTR;                /* default initialization in context of ffi */
    paramBlock.pResultFlag = NULL_PTR;          /* default initialization in context of ffi */

    ecy_hsm_AddDiagnosticStopwatch('U');

    // execute applet
    result = Applet_Function( hJob
                              , ecy_hsm_CSAI_PRIO_UNCHANGED
                              , appletFunc
                              , sizeof(paramBlock)
                              , &paramBlock
                            );

    return CSAI_ERR(result.stError);
}

/* PRQA S 1503 2 */ /*Deviation: rule_2.1_1503_CSAI */
ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SignVerifyFinish( ecy_hsm_Csai_JobHandleT hJob,
                                 const uint8 *pSign,
                                 uint32 signLength,
                                 uint32 *pResultFlag)
{
    Applet_ReturnTypeT result;
    /* PRQA S 0759 1 */ /* <Deviation: usage of union is appropriate here */
    Applet_FunctionT appletFunc = APPFUNC_ID(APPLET_ID_SIGN_VERIFY, APPLET_SIGN_VERIFY_STATE_FINAL);
    Applet_SignVerifyParamT paramBlock;

    /* Parameter update */
    /* PRQA S 2983 4 */ /* <Deviation: rule_2.2_2983 */
    paramBlock.msg = NULL_PTR;                /* default initialization in context of ffi */
    paramBlock.pSign = pSign;
    paramBlock.signLength = signLength;
    paramBlock.pResultFlag = pResultFlag;

    ecy_hsm_AddDiagnosticStopwatch('F');

    // execute applet
    result = Applet_Function( hJob
                              , ecy_hsm_CSAI_PRIO_UNCHANGED
                              , appletFunc
                              , sizeof(paramBlock)
                              , &paramBlock
                            );

    return CSAI_ERR(result.stError);
}

/* PRQA S 1503 2 */ /*Deviation: rule_2.1_1503_CSAI */
ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SignVerify( ecy_hsm_Csai_SessionHandleT hSession,
                           ecy_hsm_Csai_SignatureSchemeT scheme,
                           ecy_hsm_Csai_KeyHandleT hKey,
                           ecy_hsm_Csai_JobPriorityT priority,
                           const uint8 *msg,
                           uint32 msgLength,
                           const uint8 *pSign,
                           uint32 signLength,
                           uint32 *pResultFlag,
                           ecy_hsm_Csai_JobHandleT *phJob )
{
    /* Initialization */
    Applet_ReturnTypeT result;
    /* PRQA S 0759 1 */ /* <Deviation: usage of union is appropriate here */
    Applet_FunctionT appletFunc = APPFUNC_ID(APPLET_ID_SIGN_VERIFY, APPLET_SIGN_VERIFY_STATE_FULL);
    Applet_SignVerifyParamT paramBlock;

    CSAI_PARAM_UNUSED(priority);
    /* Parameter update */
    paramBlock.scheme = scheme;
    /* PRQA S 2983 6 */ /* <Deviation: rule_2.2_2983 */
    paramBlock.hKey = hKey;
    paramBlock.msg = msg;
    paramBlock.msgLength = msgLength;
    paramBlock.pSign = pSign;
    paramBlock.signLength = signLength;
    paramBlock.pResultFlag = pResultFlag;

    ecy_hsm_AddDiagnosticStopwatch('V');
	
    // execute applet: force background prio for RSA operations */
    result = Applet_Function( hSession, ecy_hsm_CSAI_PRIO_BACKGROUND, appletFunc, sizeof(paramBlock), &paramBlock );
    // update given job handle
    if(phJob != NULL_PTR)
    {
        *phJob = hSession;
    }

    return CSAI_ERR(result.stError);
    /* PRQA S 6007 1 */ /* <Deviation: number of function parameters is fixed by design */
}
