/*********************************************************************************************************************
*
* Description:     
* FileName:        SAIC_Clear_Noinit.c
* Company:         ZJECON
*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Copyright ZJECON 2023. All rights reserved, also regarding any disposal,
* exploitation, reproduction, editing, distribution, as well as in the event of applications
* for industrial property rights.
*
**********************************************************************************************************************
* History:
**********************************************************************************************************************
* Author            Date            Comment
**********************************************************************************************************************
  Huimin Yao      2023/08/07      initial commit
**********************************************************************************************************************/


/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include "SAIC_Clear_Noinit.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/


/******************************************************************************/
/*--------------------------------   Typedefs  -------------------------------*/
/******************************************************************************/
extern unsigned int __clear_noinit[];  /**< clear noinit entry */

void FBL_ClearNoInit(void)
{
    gFBL_CTablePtr    pBlockDest, pBlockSrc;
    unsigned int      uiLength, uiCnt;
    unsigned int     *pTable;
    /* clear table */
    pTable = (unsigned int *)&__clear_noinit;

    while (pTable)
    {
        pBlockDest.uiPtr = (unsigned int *)*pTable++;
        uiLength         = *pTable++;

        /* we are finished when length == -1 */
        if (uiLength == 0xFFFFFFFF)
        {
            break;
        }

        uiCnt = uiLength / 8;

        while (uiCnt--)
        {
            *pBlockDest.ullPtr++ = 0;
        }

        if (uiLength & 0x4)
        {
            *pBlockDest.uiPtr++ = 0;
        }

        if (uiLength & 0x2)
        {
            *pBlockDest.usPtr++ = 0;
        }

        if (uiLength & 0x1)
        {
            *pBlockDest.ucPtr = 0;
        }
    }   
}