/* Int Hint : New file created in Guam*/
/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Copyright (c) 2014 ESCRYPT GmbH, Bochum. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:$
 * $Namespace_:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef APPLET_CERT_H
#define APPLET_CERT_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "ecy_hsm_applet.h"

/**
 * @addtogroup APPLET_IMPL
 * @{
 */
#define MAX_LEN_AUTHBITS 16

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
/**
 * @brief Possible states for certificate applet
 *
 * @details
 * @section APPLET_CERT Certificate handling applet
 *
 *  * @startuml
 * state "ecy_hsm_APPLET_CERT_STATE_INJECTCERT_E" as InjectCert     : Inject Certificate and get Public Key handle
 * state "ecy_hsm_APPLET_CERT_STATE_RELEASECERT_E" as ReleaseCert   : Release injected Certificate or Public Key
 * state "ecy_hsm_APPLET_CERT_STATE_INJECTCERTGENERIC_E" as InjectCertGen           : Inject Certificate and get Certificate Handle
 * state "ecy_hsm_APPLET_CERT_STATE_GETPUBKEYFROMCERT_E" as GetPubKey           : Get Public Key from injected cert
 *
 * [*] --> InjectCert
 * InjectCert --> [*]
 *
 * [*] --> ReleaseCert
 * ReleaseCert --> [*]
 *
 * [*] --> InjectCertGen
 * InjectCertGen --> [*]
  *
 * [*] --> GetPubKey
 * GetPubKey --> [*]
 *
 * @enduml
 *
 */
typedef enum ecy_hsm_Applet_Cert_StateT
{
    ecy_hsm_APPLET_CERT_STATE_INJECTCERT_E,             //!< Certificate injection
    ecy_hsm_APPLET_CERT_STATE_RELEASECERT_E,            //!< Certificate release
    ecy_hsm_APPLET_CERT_STATE_INJECTCERTGENERIC_E,      //!< Certificate injection with Root handling
    ecy_hsm_APPLET_CERT_STATE_GETPUBKEYFROMCERT_E,      //!< Certificate get public key from injected certificate
    ecy_hsm_APPLET_CERT_STATE_GENERICPARSER_E,          //!< Parse for specific tag tree in certificate
    ecy_hsm_APPLET_CERT_STATE_INSTALLROOTCERTIFICATE_E, //!< Installation of self-signed root certificate
    /* This needs to be the final entry */
    ecy_hsm_APPLET_CERT_NUMSTATES_E                     //!< number of states
} ecy_hsm_Applet_Cert_StateT;

/* *********** Deprecated enum definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_APPLET_CERT_STATE_INJECTCERT_E
 */
#define APPLET_CERT_STATE_INJECTCERT_E ecy_hsm_APPLET_CERT_STATE_INJECTCERT_E
/**
 * @deprecated by @ref ecy_hsm_APPLET_CERT_STATE_RELEASECERT_E
 */
#define APPLET_CERT_STATE_RELEASECERT_E ecy_hsm_APPLET_CERT_STATE_RELEASECERT_E
/**
 * @deprecated by @ref ecy_hsm_APPLET_CERT_STATE_INJECTCERTGENERIC_E
 */
#define APPLET_CERT_STATE_INJECTCERTGENERIC_E ecy_hsm_APPLET_CERT_STATE_INJECTCERTGENERIC_E
/**
 * @deprecated by @ref ecy_hsm_APPLET_CERT_STATE_GETPUBKEYFROMCERT_E
 */
#define APPLET_CERT_STATE_GETPUBKEYFROMCERT_E ecy_hsm_APPLET_CERT_STATE_GETPUBKEYFROMCERT_E
/**
 * @deprecated by @ref ecy_hsm_APPLET_CERT_STATE_GENERICPARSER_E
 */
#define APPLET_CERT_STATE_GENERICPARSER_E ecy_hsm_APPLET_CERT_STATE_GENERICPARSER_E
/**
 * @deprecated by @ref ecy_hsm_APPLET_CERT_STATE_INSTALLROOTCERTIFICATE_E
 */
#define APPLET_CERT_STATE_INSTALLROOTCERTIFICATE_E ecy_hsm_APPLET_CERT_STATE_INSTALLROOTCERTIFICATE_E
/**
 * @deprecated by @ref ecy_hsm_APPLET_CERT_STATE_INSTALLROOTCERTIFICATE_E
 */
#define APPLET_CERT_NUMSTATES_E ecy_hsm_APPLET_CERT_NUMSTATES_E
/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_Applet_Cert_StateT
 */
#define Applet_Cert_StateT ecy_hsm_Applet_Cert_StateT
/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
/**
 * @brief CERT applet control structures
 */
extern const Applet_ts Applet_Cert_HSM;

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/

/**
 * @}
 */
#endif // _APPLET_CHKSUM_H_
