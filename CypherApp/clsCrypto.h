#pragma once
#include <string>
class clsCrypto
{
public:
	clsCrypto();	//konstruktor
	~clsCrypto();	//destruktor
	bool Encrypt(const char* chSource, const char* chDestionation);
	bool Decrypt(const char* chSource, const char* chDestionation);
	bool EncryptAES(const char* chSource, const char* chDestionation);
	bool DecryptAES(const char* chSource, const char* chDestionation);
	bool SetPassword(const char* chPassword);
private:
	char EncryptXOR(char chSource);
	char DecryptXOR(char chSource);
	char chPassword;
	std::string strPassword;
	std::string iv = "qwertzuiopasdfgh";
};

