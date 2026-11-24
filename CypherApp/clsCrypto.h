#pragma once
class clsCrypto
{
public:
	clsCrypto();	//konstruktor
	~clsCrypto();	//destruktor
	bool Encrypt(const char* chSource, const char* chDestionation);
	bool Decrypt(const char* chSource, const char* chDestionation);
	bool SetPassword(const char* chPassword);
private:
	char EncryptXOR(char chSource);
	char DecryptXOR(char chSource);
	char chPassword;
};

