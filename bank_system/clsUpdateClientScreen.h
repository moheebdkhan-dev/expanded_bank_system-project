#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsScreen.h"

using namespace std;

class clsUpdateClientScreen : protected clsScreen
{
private:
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
public :
	static void UpdateClient() {
		_DrawScreenHeader("Update Client Screen");
		cout << "Please enter the account number? ";
		string AccNumber = clsString::ReadString();
		while (!clsBankClient::DoesClientExist(AccNumber)) {
			cout << "Client with account number [" << AccNumber << "] was not found, enter another one ";
			AccNumber = clsString::ReadString();
		}
		clsBankClient Client = clsBankClient::Find(AccNumber);
		_PrintClient(Client);
		cout << "\nUpdate Info:\n";
		cout << "______________________\n";
		ReadClientInfo(Client);
		clsBankClient::enSaveResults SaveResult = Client.Save();
		switch (SaveResult) {
		case clsBankClient::enSaveResults::svSucceeded:
			cout << "\nClient was updated successfuly :-)\n\n";
			_PrintClient(Client);
			break;
		}
	}
};

