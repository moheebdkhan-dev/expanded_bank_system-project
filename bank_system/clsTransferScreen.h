#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTransferScreen :protected clsScreen
{
private:
	static string _ReadExistedAccNumber() {
		string AccNumber = clsString::ReadString();
		while (!clsBankClient::DoesClientExist(AccNumber)) {
			cout << "Client with account number [" << AccNumber << "] was not found, Enter another one.";
			AccNumber = clsString::ReadString();
		}
		return AccNumber;
	}
	static void _PrintShortClient(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nAcc. Number : " << Client.getAccountNumber();
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";

	}
	static double _ReadAvailableAmount(clsBankClient ClientToTransferFrom) {
		double Amount = clsInputValidate::ReadNumber<double>("Invalid input, Enter again ");
		while (Amount > ClientToTransferFrom.AccountBalance) {
			cout << "Amount exceeds the available balance, Enter another amount. ";
			Amount = clsInputValidate::ReadNumber<double>("Invalid input, Enter again. ");
		}
		return Amount;
	}
public:
	static void ShowTransferScreen() {
		_DrawScreenHeader("Transfer Screen");

		cout << "\nEnter the account number you want to transfer from. ";
		string AccNumberFrom = _ReadExistedAccNumber();
		clsBankClient ClientToTransferFrom = clsBankClient::Find(AccNumberFrom);
		_PrintShortClient(ClientToTransferFrom);

		cout << "\nEnter the account number you want to transfer to. ";
		string AccNumberTo = _ReadExistedAccNumber();
		clsBankClient ClientToTransferTo = clsBankClient::Find(AccNumberTo);
		_PrintShortClient(ClientToTransferTo);

		cout << "\nEnter the amount you want to transfer. ";
		double AmountToTransfer = _ReadAvailableAmount(ClientToTransferFrom);

		char Answer;
		cout << "\nAre you sure you want to perform this operation? y,n ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			if (ClientToTransferFrom.Transfer(ClientToTransferTo, AmountToTransfer)) {
				cout << "\nOperation was performed successfully :-)\n";
				_PrintShortClient(ClientToTransferFrom);
				_PrintShortClient(ClientToTransferTo);
			}
			else {
				cout << "\nOperation faild :-(\n";
			}
		}
	}
};

