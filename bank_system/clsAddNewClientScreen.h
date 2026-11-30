#pragma once
#include <iostream>
#include "clsString.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
private :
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
	static void ReadClientInfo(clsBankClient& Client) {
		cout << "Enter First Name:\n";
		Client.FirstName = clsString::ReadString();
		cout << "Enter Last Name:\n";
		Client.LastName = clsString::ReadString();
		cout << "Enter Email:\n";
		Client.Email = clsString::ReadString();
		cout << "Enter Phone:\n";
		Client.Phone = clsString::ReadString();
		cout << "Enter Pin Code:\n";
		Client.PinCode = clsString::ReadString();
		cout << "Enter Account Balance:\n";
		Client.AccountBalance = clsInputValidate::ReadNumber<double>("Invalid input, enter again ");
	}

public:

	static void AddClient() {
		_DrawScreenHeader("Add New Client Screen");
		cout << "Enter the account number. ";
		string AccNumber = clsString::ReadString();
		while (clsBankClient::DoesClientExist(AccNumber)) {
			cout << "Client with account number [" << AccNumber << "] already exists, enter another account number. ";
			AccNumber = clsString::ReadString();
		}
		clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccNumber);
		ReadClientInfo(NewClient);
		clsBankClient::enSaveResults SaveResult = NewClient.Save();
		switch (SaveResult) {
		case clsBankClient::enSaveResults::ClientAddedSuccessfully:
			cout << "\nClient was added successfully :-)\n";
			_PrintClient(NewClient);
			break;
		case clsBankClient::enSaveResults::FaildAccNumberInUse:
			cout << "\nAccount Number is already in use.\n";
			break;
		case clsBankClient::enSaveResults::svFaildEmptyObject:
			cout << "\nEmpty object\n";
			break;
		}
	}

};

