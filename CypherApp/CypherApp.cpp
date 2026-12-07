// CypherApp.cpp : Tento soubor obsahuje funkci main. Provádění programu se tam zahajuje a ukončuje.
//

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include "clsCrypto.h"

int main()
{
	clsCrypto objCrypto;
	char password[17];
	char source[100];
	char dest[100];
	char op = 0;
	do {
		printf("Select password: ");
		scanf_s("%s\0", password, (unsigned)sizeof(password));
	} while (strlen(password) != 16);
	objCrypto.SetPassword(&password[0]);

	printf("Select source file: ");
	scanf_s("%s", source, sizeof(source));

	printf("Select destination file: ");
	scanf_s("%s", dest, sizeof(dest));

	printf("Select operation: \n e - encrypt \n d - decrypt ");
	if (scanf_s(" %c", &op, 1) != 1) {
		printf("Could not read operation.\n");
		return 1;
	}

	if (op == 'e') {
		if (!objCrypto.EncryptAES(source, dest)) {
			printf("Encryption failed.\n");
			return 1;
		}
	}
	else if (op == 'd') {
		if (!objCrypto.DecryptAES(source, dest)) {
			printf("Decryption failed.\n");
			return 1;
		}
	}
	else {
		printf("Choose 'e' or 'd'.\n");
		return 1;
	}
	return 0;
}
