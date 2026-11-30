#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsString.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsWithdrawScreen :protected clsScreen
{
private:
	static string _ReadExistedAccountNumber() {
		string AccNumber;
		cout << "Enter the account number. ";
		AccNumber = clsString::ReadString();
		while (!clsBankClient::DoesClientExist(AccNumber)) {
			cout << "Client with account number [" << AccNumber << "] was not found, enter another one. ";
			AccNumber = clsString::ReadString();
		}
		return AccNumber;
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
public:
	static void ShowWithdrawScreen() {
		_DrawScreenHeader("Withdraw Screen");
		string AccNumber = _ReadExistedAccountNumber();
		clsBankClient ClientToWithdraw = clsBankClient::Find(AccNumber);
		_PrintClient(ClientToWithdraw);
		cout << "\nEnter the amount you want to withdraw\n";
		double Amount = clsInputValidate::ReadNumber<double>
		("Invalid input, Enter again\n");
		cout << "Are you sure you want to perform this transaction? y,n ";
		char Answer = clsString::ReadChar();
		if (tolower(Answer) == 'y') {

			if (ClientToWithdraw.Withdraw(Amount)) {
				cout << "\nTransaction was performed successfuly\n";
				cout << "New Balance : " << ClientToWithdraw.AccountBalance << endl;
			}

			else {
				cout << "\nThe amount exceeds your balance.\n";
			}
		}
		else {
			cout << "\nTransaction was cancelled\n";
		}
	}
};

