#include "clsCrypto.h"
#include <iostream>
#include <stdio.h>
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
bool clsCrypto::SetPassword(const char* strPassword) {
	for (int i = 0; strPassword[i] != 0; i++) {
		chPassword = (chPassword + strPassword[i]) % 255;
	}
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