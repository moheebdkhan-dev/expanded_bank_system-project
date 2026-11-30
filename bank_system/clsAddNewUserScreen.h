#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsString.h"

class clsAddNewUserScreen :protected clsScreen
{
private:
	static short _ReadPermissions() {
		cout << "Do you want to give full access to this user? y,n ";
		char Answer = clsString::ReadChar();
		if (tolower(Answer) == 'y') {
			return -1;
		}
		short Permissions = 0;
		cout << "Do you want to give access to :\n";
		cout << "\nShow clients list? y/n ";
		char PartialPermissions = clsString::ReadChar();
		if (tolower((PartialPermissions)) == 'y') {
			Permissions += clsUser::enPermissions::eShowClientsList;
		}
		cout << "\nAdd new client? y/n ";
		PartialPermissions = clsString::ReadChar();
		if (tolower((PartialPermissions)) == 'y') {
			Permissions += clsUser::enPermissions::eAddNewClient;
		}
		cout << "\nDelete client? y/n ";
		PartialPermissions = clsString::ReadChar();
		if (tolower((PartialPermissions)) == 'y') {
			Permissions += clsUser::enPermissions::eDeleteClient;
		}
		cout << "\nUpdate client? y/n ";
		PartialPermissions = clsString::ReadChar();
		if (tolower((PartialPermissions)) == 'y') {
			Permissions += clsUser::enPermissions::eUpdateClient;
		}
		cout << "\nFind client by account number? y/n ";
		PartialPermissions = clsString::ReadChar();
		if (tolower((PartialPermissions)) == 'y') {
			Permissions += clsUser::enPermissions::eFindClient;
		}
		cout << "\nTransactions menu? y/n ";
		PartialPermissions = clsString::ReadChar();
		if (tolower((PartialPermissions)) == 'y') {
			Permissions += clsUser::enPermissions::eTransactions;
		}
		cout << "\nManage users? y/n ";
		PartialPermissions = clsString::ReadChar();
		if (tolower((PartialPermissions)) == 'y') {
			Permissions += clsUser::enPermissions::eManageUsers;
		}
		cout << "\nShow Logins list? y/n ";
		PartialPermissions = clsString::ReadChar();
		if (tolower((PartialPermissions)) == 'y') {
			Permissions += clsUser::enPermissions::eShowLoginsScreen;
		}
		return  Permissions;
	}

	static void _PrintUserCard(clsUser User) {
		cout << "\nUser Card:\n";
		cout << "--------------------------\n";
		cout << "First Name : " << User.FirstName << endl;
		cout << "Last Name : " << User.LastName << endl;
		cout << "Full Name : " << User.FullName() << endl;
		cout << "Email : " << User.Email << endl;
		cout << "Phone : " << User.Phone << endl;
		cout << "Username : " << User.Username;
		cout << "\nPassword : " << User.Password;
		cout << "\nPermission : " << User.Permissions << endl;

	}

	static void _ReadUserInfo(clsUser& User) {
		cout << "Enter the first name : ";
		User.FirstName = clsString::ReadString();
		cout << "Enter the last name : ";
		User.LastName = clsString::ReadString();
		cout << "Enter the Email : ";
		User.Email = clsString::ReadString();
		cout << "Enter the phone number : ";
		User.Phone = clsString::ReadString();
		cout << "Enter the password : ";
		User.Password = clsString::ReadString();
		User.Permissions = _ReadPermissions();
	}
public:
	static void ShowAddNewUserScreen() {
		_DrawScreenHeader("Add New User Screen");
		cout << "Enter the username : ";
		string Username = clsString::ReadString();
		while (!clsUser::Find(Username).IsEmpty()) {
			cout << "User with [" << Username << "] is already in use, enter another one : ";
			Username = clsString::ReadString();
		}
		clsUser UserToAdd = clsUser::GetAddNewUserObject(Username);
		_ReadUserInfo(UserToAdd);
		UserToAdd.Save();
		cout << "\nUser was Added successfully :-)\n";
		_PrintUserCard(UserToAdd);
	}
};

