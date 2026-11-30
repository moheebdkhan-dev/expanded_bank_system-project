#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsString.h"

class clsDeleteUserScreen:protected clsScreen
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
	static void ShowDeleteUserScreen() {
		_DrawScreenHeader("Delete User Screen");
		cout << "Enter the username : \n";
		string Username = clsString::ReadString();
		clsUser UserToDelete = clsUser::Find(Username);
		while (UserToDelete.IsEmpty()) {
			cout << "User with [" << Username << "] does not exist, enter another one\n";
			Username = clsString::ReadString();
			UserToDelete = clsUser::Find(Username);
		}
		_PrintUserCard(UserToDelete);

		cout << "\nAre you sure you want to delete this user? y,n ";
		char Answer = clsString::ReadChar();
		if (tolower(Answer) == 'y') {
			if (UserToDelete.Delete())
			{
				cout << "\nUser was deleted successfully :-)\n";
				_PrintUserCard(UserToDelete);
			}
			else {
				cout << "\nsomething went wrong\n";
			}
		}
		else {
			cout << "\nOperation was cancelled\n";
		}
	}
};

