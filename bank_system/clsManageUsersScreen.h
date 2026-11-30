#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListClientsScreen.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

class clsManageUsersScreen : protected clsScreen
{
private:
	enum enManageUsersMenuOptions { eListUsers = 1, eAddNewUser = 2,
		eDeleteUser = 3, eUpdateUserInfo = 4, eFindUser = 5, eGoBackToMainMenu = 6 };

	static void _ShowOptions() {
		cout << "\n\t\t\t\t=========================================\n";
		cout << "\t\t\t\t\t\t Manage Users Menu";
		cout << "\n\t\t\t\t=========================================\n";
		cout << "\t\t\t\t [1] List Users\n";
		cout << "\t\t\t\t [2] Add New User\n";
		cout << "\t\t\t\t [3] Delete User\n";
		cout << "\t\t\t\t [4] Update User\n";
		cout << "\t\t\t\t [5] Find User\n";
		cout << "\t\t\t\t [6] Go Back To Main Menu\n";
		cout << "\n\t\t\t\t=========================================\n";
	}

	static enManageUsersMenuOptions _ReadUserOption() {
		short Option;
		cout << "Enter what do you want to do? [1 - 6] ";
		Option = clsInputValidate::ReadNumberBetween<int>
		(1, 6, "Invalid input, Enter a number between [1 - 6] ");
		return (enManageUsersMenuOptions)Option;
	}

	static void _ListUsers() {
		clsListUsersScreen::ShowUsersScreen();
	}

	static void _AddNewUser() {
		//cout << "\nAdd User here\n";
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	static void _DeleteUser() {
		//cout << "\nDelete User here\n";
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}

	static void _UpdateUserInfo() {
		//cout << "\nUpdate user info here\n";
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}

	static void _FindUser() {
		//cout << "\nFind user here\n";
		clsFindUserScreen::ShowFindUserScreen();
	}

	static void _GoToManageUsersScreen() {
		cout << "\nPress any key to go back to manage users screen...\n";
		system("pause>0");
		ShowManageUsersMenu();
	}

	static void _PerformUserOption(enManageUsersMenuOptions Option) {
		switch (Option) {
		case enManageUsersMenuOptions::eListUsers:
			system("cls");
			_ListUsers();
			_GoToManageUsersScreen();
			break;
		case enManageUsersMenuOptions::eAddNewUser:
			system("cls");
			_AddNewUser();
			_GoToManageUsersScreen();
			break;
		case enManageUsersMenuOptions::eDeleteUser:
			system("cls");
			_DeleteUser();
			_GoToManageUsersScreen();
			break;
		case enManageUsersMenuOptions::eUpdateUserInfo:
			system("cls");
			_UpdateUserInfo();
			_GoToManageUsersScreen();
			break;
		case enManageUsersMenuOptions::eFindUser:
			system("cls");
			_FindUser();
			_GoToManageUsersScreen();
			break;
		case enManageUsersMenuOptions::eGoBackToMainMenu:
			break;
		}
	}
public:
	static void ShowManageUsersMenu() {
		system("cls");
		_DrawScreenHeader("Manage Users Screen");
		_ShowOptions();
		_PerformUserOption(_ReadUserOption());
	}
};

