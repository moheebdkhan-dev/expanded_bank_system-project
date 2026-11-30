#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "Global.h"
#include "clsMainMenuScreen.h"

class clsLoginScreen :protected clsScreen
{
private:
	static bool _Login() {

	}
public:

	static bool ShowLoginScreen() {
		system("cls");
		_DrawScreenHeader("Login Screen");
		string Username, Password;

		bool LoginFaild = false;
		short trials = 2;
		do{
			if (LoginFaild) {
				cout << "\nInvalid Username/Password\n";
				printf("You have only %d trials left\n", trials);
				trials--;
			}
			cout << "\nEnter the username : ";
			cin >> Username;

			cout << "Enter the password : ";
			cin >> Password;

			LoggedinUser = clsUser::Find(Username, Password);
			LoginFaild = LoggedinUser.IsEmpty();
		} while (LoginFaild && trials > 0);
		if (trials == 0) {
			cout << "Invalid Username/Password\n";
			cout << "\nYou are locked after 3 faild trials\n";
			return false;
		}
		::LoggedinUser.RegisterLoginDataInFile();
		clsMainMenuScreen::ShowMainMenu();
		return true;
	}
};

