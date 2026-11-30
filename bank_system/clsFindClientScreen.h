#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsString.h"
#include "clsScreen.h"

using namespace std;

class clsFindClientScreen :protected clsScreen
{
private:
	static void _PrintClient(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << Client.FirstName;
		cout << "\nLastName    : " << Client.LastName;
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nEmail       : " << Client.Email;
		cout << "\nPhone       : " << Client.Phone;
		cout << "\nAcc. Number : " << Client.getAccountNumber();
		cout << "\nPassword    : " << Client.PinCode;
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";

	}

public:
	static void FindClient() {
		_DrawScreenHeader("Find Client Screen");
		cout << "Enter the account number ";
		string AccNumber = clsString::ReadString();
		clsBankClient ClientToFind = clsBankClient::Find(AccNumber);
		while (ClientToFind.IsEmpty()) {
			cout << "Client with account number [" << AccNumber << "] does not exist.\n";
			cout << "Enter another account number ";
			AccNumber = clsString::ReadString();
			ClientToFind = clsBankClient::Find(AccNumber);
		}
		cout << "\nAccount Number Found :-)\n";
		_PrintClient(ClientToFind);
	}
};

