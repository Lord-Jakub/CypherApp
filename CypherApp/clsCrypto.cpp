#include "clsCrypto.h"
#include "Encryptions/Encryptions.h"

#include <iostream>
#include <cstdio>
#include <string>
#include <stdlib.h>
// ------------------------------
// constructor
// ------------------------------
clsCrypto::clsCrypto() {
	chPassword = 0;
}
// ------------------------------
// destructor
// ------------------------------
clsCrypto::~clsCrypto() {

}
// ------------------------------
// Encrypt
// ------------------------------
bool clsCrypto::Encrypt(const char* chSource, const char* chDestionation) {
	FILE* p_mFileSource;
	FILE* p_mFileDest;
	char lchBuffer;
	int lintCount;

	fopen_s(&p_mFileSource, chSource, "r");
	fopen_s(&p_mFileDest, chDestionation, "w");

	do
	{
		lintCount = fread_s(&lchBuffer, sizeof(lchBuffer), sizeof(lchBuffer), 1, p_mFileSource);
		lchBuffer = EncryptXOR(lchBuffer);
		fwrite(&lchBuffer, sizeof(lchBuffer), 1, p_mFileDest);
	} while (lintCount > 0);

	fflush(p_mFileDest);

	fclose(p_mFileSource);
	fclose(p_mFileDest);
	return true;
}
// ------------------------------
// Decrypt
// ------------------------------
bool clsCrypto::Decrypt(const char* chSource, const char* chDestionation) {
	FILE* p_mFileSource;
	FILE* p_mFileDest;
	char lchBuffer;
	int lintCount;

	fopen_s(&p_mFileSource, chSource, "r");
	fopen_s(&p_mFileDest, chDestionation, "w");

	do
	{
		lintCount = fread_s(&lchBuffer, sizeof(lchBuffer), sizeof(lchBuffer), 1, p_mFileSource);
		lchBuffer = DecryptXOR(lchBuffer);
		fwrite(&lchBuffer, sizeof(lchBuffer), 1, p_mFileDest);
	} while (lintCount > 0);

	fflush(p_mFileDest);

	fclose(p_mFileSource);
	fclose(p_mFileDest);
	return true;
}
// ------------------------------
// SetPassword
// ------------------------------
bool clsCrypto::SetPassword(const char* p_chPassword) {
	for (int i = 0; p_chPassword[i] != 0; i++) {
		chPassword = (chPassword + p_chPassword[i]) % 255;
	}
	strPassword = p_chPassword;
	return true;
}
// ------------------------------
// EncryptXOR
// ------------------------------
char clsCrypto::EncryptXOR(char chSource) {
	return chSource ^ chPassword;
}
// ------------------------------
// DecryptXOR
// ------------------------------
char clsCrypto::DecryptXOR(char chSource) {
	return chSource ^ chPassword;
}

// ------------------------------
// EncryptAES
// ------------------------------
bool clsCrypto::EncryptAES(const char* chSource, const char* chDestination)
{
	FILE* p_mFileSource;
	FILE* p_mFileDest;

	std::string lstrBuffer;
	std::string lstrData;

	fopen_s(&p_mFileSource, chSource, "rb");
	fopen_s(&p_mFileDest, chDestination, "wb");

	if (p_mFileSource == nullptr || p_mFileDest == nullptr)
	{
		return false;
	}

	char lchBuffer[4096];
	size_t lintCount;

	do
	{
		lintCount = fread(lchBuffer, 1, sizeof(lchBuffer), p_mFileSource);

		lstrData.append(lchBuffer, lintCount);

	} while (lintCount > 0);

	AES* p_AES = new AES(strPassword);

	CBC l_CBC(p_AES, iv);

	lstrBuffer = l_CBC.encrypt(lstrData);

	fwrite(lstrBuffer.data(), 1, lstrBuffer.size(), p_mFileDest);

	fflush(p_mFileDest);

	fclose(p_mFileSource);
	fclose(p_mFileDest);

	delete p_AES;

	return true;
}

// ------------------------------
// DecryptAES
// ------------------------------
bool clsCrypto::DecryptAES(const char* chSource, const char* chDestination)
{
	FILE* p_mFileSource;
	FILE* p_mFileDest;

	std::string lstrBuffer;
	std::string lstrData;

	fopen_s(&p_mFileSource, chSource, "rb");
	fopen_s(&p_mFileDest, chDestination, "wb");

	if (p_mFileSource == nullptr || p_mFileDest == nullptr)
	{
		return false;
	}

	char lchBuffer[4096];
	size_t lintCount;

	do
	{
		lintCount = fread(lchBuffer, 1, sizeof(lchBuffer), p_mFileSource);

		lstrData.append(lchBuffer, lintCount);

	} while (lintCount > 0);

	AES* p_AES = new AES(strPassword);

	CBC l_CBC(p_AES, iv);

	lstrBuffer = l_CBC.decrypt(lstrData);

	fwrite(lstrBuffer.data(), 1, lstrBuffer.size(), p_mFileDest);

	fflush(p_mFileDest);

	fclose(p_mFileSource);
	fclose(p_mFileDest);

	delete p_AES;

	return true;
}