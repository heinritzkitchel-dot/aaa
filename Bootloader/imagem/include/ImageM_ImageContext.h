/*********************************************************************************************************************
*
* Description:     
* FileName:        ImageM_ImageContext.h
* Company:         ETAS GmbH (www.etas.com)
*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Copyright ETAS GmbH 2021. All rights reserved, also regarding any disposal,
* exploitation, reproduction, editing, distribution, as well as in the event of applications
* for industrial property rights.
*
**********************************************************************************************************************
* History:
**********************************************************************************************************************
* Author        Date            Comment
**********************************************************************************************************************
UCN1HC          2021/25/12      initial commit
**********************************************************************************************************************/

#ifndef  IMAGEM_IMAGE_CONTEXT_H
#define  IMAGEM_IMAGE_CONTEXT_H

/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/

#include "Std_Types.h"
/*********************************************************************************************************************
* Exported Defines
*********************************************************************************************************************/
#define IMAGEM_SHA256_DIGEST_LEN   32u

#define NO_ERROR        0x00U            /** \brief No error occurs **/
#define ERROR_01        0x95U            /** \brief Module ID Mismatch **/
#define ERROR_02        0x96U            /** \brief Certificate signature verification failed **/
#define ERROR_03        0x97U            /** \brief Signature verification failed **/
#define ERROR_04        0x98U            /** \brief The address of the application software or application data to be refreshed is not in the refresh range **/
#define ERROR_05        0x99U            /** \brief The version of the application software to be refreshed is lower than the current application software **/

/*********************************************************************************************************************
* Exported Macros
*********************************************************************************************************************/


/*********************************************************************************************************************
* Exported Types
*********************************************************************************************************************/

typedef struct
{
    uint8 imageId;
    uint32 blockOffset;
    uint32 blockLength;
    uint32 imageCrC;
    boolean isInit;
}ImageM_ImageContextType;

typedef enum
{
    IMAGEM_SWDL_STATE_NONE = 0,     
    IMAGEM_SWDL_STATE_ABORT,        /*Reject further request */
}ImageM_SWDL_StateType;

/*********************************************************************************************************************
* Exported Variables
*********************************************************************************************************************/


/*********************************************************************************************************************
* Exported Functions
*********************************************************************************************************************/
extern ImageM_SWDL_StateType ImageM_GetImgSWDLStateInstance(void);
extern void ImageM_SetImgSWDLStateInstance(ImageM_SWDL_StateType SWDL_State);

extern ImageM_ImageContextType *ImageM_GetImgContextInstance(void);
extern Std_ReturnType ImageM_CopyDrvToRam(void);
extern Std_ReturnType ImageM_ClrRamFlsDrv(void);
extern Std_ReturnType ImageM_InitImageBlock(ImageM_ImageContextType * const pImageContext,
                                                uint8 imageId,
                                                uint32 blockOffset,
                                                uint32 blockLength);

extern Std_ReturnType ImageM_ImageBlockErase(ImageM_ImageContextType * const pImageContext);

extern Std_ReturnType ImageM_ImageBlockWrite(ImageM_ImageContextType * const pImageContext,
                                                uint32 offset,
                                                const uint8 *pData,
                                                uint32 len);

extern Std_ReturnType ImageM_InitHashSHA256Block(ImageM_ImageContextType * const pImageContext);
extern Std_ReturnType ImageM_SHA256HashBlockUpdate(ImageM_ImageContextType * const pImageContext,
                                                    const uint8 *pData,
                                                    uint32 length);
extern uint8 *ImageM_SHA256HashBlockFinish(ImageM_ImageContextType * const pImageContext);

extern Std_ReturnType ImageM_X509CertVerify(ImageM_ImageContextType * const pImageContext,
                                                const uint8 *pCert,
                                                uint32 length);
extern Std_ReturnType ImageM_InitSignature(ImageM_ImageContextType * const pImageContext);
extern Std_ReturnType ImageM_SignatureAdddata(ImageM_ImageContextType * const pImageContext,
                                                const uint8 *pData,
                                                uint32 length);
extern Std_ReturnType ImageM_SignatureFinishAndVerify(ImageM_ImageContextType * const pImageContext,
                                                const uint8 *pSignature,
                                                uint32 length);
extern Std_ReturnType ImageM_CertificateCloseSession(void);
#endif
