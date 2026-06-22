#ifndef TEST_H
#define TEST_H

#include "Common_Drv.h"

Common_ResultStatusType Test_Aes128Cbc(void);
Common_ResultStatusType Test_Aes128Gcm(void);
Common_ResultStatusType Test_Aes128Cmac(void);
Common_ResultStatusType Test_Sha256(void);
Common_ResultStatusType Test_KmuMasterKey(void);
Common_ResultStatusType Test_VerifyStoredKeys(void);
Common_ResultStatusType Test_InjectAesKey(void);
Common_ResultStatusType Test_InjectAesKey_Direct(void);
Common_ResultStatusType Test_RsaSignVerify(void);
void Test_SecureModeBackdoor(void);
Common_ResultStatusType Test_RandomGenerate(void);
boolean Test_IsAesKey0Present(void);
Common_ResultStatusType Test_InjectAesKeyId1(void);
boolean Test_IsSecurityMode(void);

#endif /* TEST_H */
