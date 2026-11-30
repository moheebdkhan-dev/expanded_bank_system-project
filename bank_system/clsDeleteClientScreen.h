#pragma once
#include <iostream>
#include <vector>

using namespace std;

class clsDeleteClientScreen : protected clsScreen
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
public :

	static void DeleteClient() {
		clsScreen::_DrawScreenHeader("Delete Client Screen");
		cout << "Enter the account number of the client you want to delet. ";
		string AccNumber = clsString::ReadString();
		while (!clsBankClient::DoesClientExist(AccNumber)) {
			cout << "Client with account number [" << AccNumber << "] was not found, enter another one ";
			AccNumber = clsString::ReadString();
		}
		clsBankClient ClientToDelete = clsBankClient::Find(AccNumber);
		_PrintClient(ClientToDelete);
		cout << "Are you sure you want to delete this client? y,n ";
		char Answer;
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {

			ClientToDelete.Delete();

			cout << "Client was deleted successfully :-)\n";

			_PrintClient(ClientToDelete);
		}
	}

};

