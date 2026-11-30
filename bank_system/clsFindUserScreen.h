#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsString.h"

class clsFindUserScreen:protected clsScreen
{
private:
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

public:
	static void ShowFindUserScreen() {
		_DrawScreenHeader("Find User Screen");
		cout << "Enter the username : \n";
		string Username = clsString::ReadString();
		clsUser UserToDelete = clsUser::Find(Username);
		while (UserToDelete.IsEmpty()) {
			cout << "User with [" << Username << "] does not exist, enter another one\n";
			Username = clsString::ReadString();
			UserToDelete = clsUser::Find(Username);
		}
		_PrintUserCard(UserToDelete);
	}
};

