// CypherApp.cpp : Tento soubor obsahuje funkci main. Provádění programu se tam zahajuje a ukončuje.
//

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include "clsCrypto.h"

int main()
{
	clsCrypto objCrypto;
	char password[100];
	char source[100];
	char dest[100];
	char op = 0;

	printf("Select password: ");
	scanf_s("%s", password, sizeof(password));
	objCrypto.SetPassword(&password[0]);

	printf("Select source file: ");
	scanf_s("%s", source, sizeof(source));

	printf("Select destination file: ");
	scanf_s("%s", dest, sizeof(dest));

	printf("Select operation: \n e - encrypt \n d - decrypt ");
	scanf("%c", &op, sizeof(op));

	if (op == 'e') {
		objCrypto.Encrypt(source, dest);
	}
	else {
		objCrypto.Decrypt(source, dest);
	}
}
