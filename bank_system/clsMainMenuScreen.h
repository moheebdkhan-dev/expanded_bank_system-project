#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListClientsScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "Global.h"
#include "clsLoginScreen.h"
#include "clsShowLoginsScreen.h"
#include "clsCurrencyExchangeScreen.h"

using namespace std;

class clsMainMenuScreen : protected clsScreen
{
private:
	enum enMainMenuOptions {
		eShowClientsList = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClientInfo = 4, eFindClient = 5, eTransactions = 6, eManageUsers = 7, eShowLoginsData = 8, eCurrencyExchange = 9, eLogout = 10
	};
	static void _GoBackToMainMenu() {
		cout << "\nPress any key to go back to main menu...\n";
		system("pause>0");
		ShowMainMenu();
	}

	static void _ShowAllClientsList() {
		if (!_IsAllowedToAccess(clsUser::enPermissions::eShowClientsList)) {
			return;
		}
		clsListClientsScreen::ShowClientsList();
	}

	static void _AddNewClient() {
		if (!_IsAllowedToAccess(clsUser::enPermissions::eAddNewClient)) {
			return;
		}
		clsAddNewClientScreen::AddClient();
	}

	static void _DeleteClient() {
		if (!_IsAllowedToAccess(clsUser::enPermissions::eDeleteClient)) {
			return;
		}
		clsDeleteClientScreen::DeleteClient();
	}

	static void _UpdateClient() {
		if (!_IsAllowedToAccess(clsUser::enPermissions::eUpdateClient)) {
			return;
		}
		clsUpdateClientScreen::UpdateClient();
	}

	static void _FindClient() {
		if (!_IsAllowedToAccess(clsUser::enPermissions::eFindClient)) {
			return;
		}
		clsFindClientScreen::FindClient();
	}

	static void _Transactions() {
		if (!_IsAllowedToAccess(clsUser::enPermissions::eTransactions)) {
			return;
		}
		clsTransactionsScreen::ShowTransactionsMenuScreen();
	}

	static void _ManageUsers() {
		if (!_IsAllowedToAccess(clsUser::enPermissions::eManageUsers)) {
			return;
		}
		clsManageUsersScreen::ShowManageUsersMenu();
	}

	static void _ShowLoginsData() {
		if (!_IsAllowedToAccess(clsUser::enPermissions::eShowLoginsScreen))
			return;
		clsShowLoginsScreen::ShowLoginsScreen();
	}

	static void _CurrencyExchange() {
		clsCurrencyExchangeScreen::ShowCurrencyExchangeScreen();
	}

	static void _Logout() {
		::LoggedinUser = clsUser::Find("");
		// when i want to log out i can't call the login screen here, because it's already called in the main function and waiting for operations to finish.
		// this type of errors is called circular reference.
		// explanation : loginScreen -> mainMenuScreen -
		//                     ^_______________________|   
		// so to solve this problem i go back in the call stack until i find the login screen which is the screen that i want to be directed to after logout.
		// after this _Logout function back to ShowMainMenuScreen function back to Login function so i repeat login screen by while true.
	}

	static void _DrawHeader() {
		cout << "\n\t\t\t\t=========================================\n";
		cout << "\t\t\t\t\t\tMain Menu";
		cout << "\n\t\t\t\t=========================================\n";
	}

	static void _ShowOptions() {
		cout << "\t\t\t\t [1] Show clients list\n";
		cout << "\t\t\t\t [2] Add new client\n";
		cout << "\t\t\t\t [3] Delete Client\n";
		cout << "\t\t\t\t [4] Update Client Info\n";
		cout << "\t\t\t\t [5] Find client by Account Number\n";
		cout << "\t\t\t\t [6] Transactions\n";
		cout << "\t\t\t\t [7] Manage users\n";
		cout << "\t\t\t\t [8] Show Logins Data\n";
		cout << "\t\t\t\t [9] Currency Exchange\n";
		cout << "\t\t\t\t [10] Logout\n";
		cout << "\n\t\t\t\t=========================================\n";
	}

	static void _PerformMainMenuOption(enMainMenuOptions Option) {
		switch (Option) {
		case enMainMenuOptions::eShowClientsList:
		{
			system("cls");
			_ShowAllClientsList();
			_GoBackToMainMenu();
			break;
		}
		case enMainMenuOptions::eAddNewClient:
		{
			system("cls");
			_AddNewClient();
			_GoBackToMainMenu();
			break;
		}
		case enMainMenuOptions::eDeleteClient:
		{
			system("cls");
			_DeleteClient();
			_GoBackToMainMenu();
			break;
		}
		case enMainMenuOptions::eUpdateClientInfo:
		{
			system("cls");
			_UpdateClient();
			_GoBackToMainMenu();
			break;
		}
		case enMainMenuOptions::eFindClient:
		{
			system("cls");
			_FindClient();
			_GoBackToMainMenu();
			break;
		}
		case enMainMenuOptions::eTransactions:
		{
			system("cls");
			_Transactions();
			_GoBackToMainMenu();
			break;
		}
		case enMainMenuOptions::eManageUsers:
		{
			system("cls");
			_ManageUsers();
			_GoBackToMainMenu();
			break;
		}
		case enMainMenuOptions::eShowLoginsData: {
			system("cls");
			_ShowLoginsData();
			_GoBackToMainMenu();
			break;
		}
		case enMainMenuOptions::eCurrencyExchange: {
			system("cls");
			_CurrencyExchange();
			_GoBackToMainMenu();
			break;
		}
		case enMainMenuOptions::eLogout:
		{
			system("cls");
			_Logout();
			break;
		}
		}

	}

	static enMainMenuOptions _ReadUserOption() {
		cout << "\nChoose what do you want to do? [1 - 10] ";
		short Option = clsInputValidate::ReadNumberBetween<int>
		(1, 10, "Enter a number between [1 - 10] ");
		return (enMainMenuOptions)Option;

	}
public:
	static void ShowMainMenu() {
		system("cls");
		_DrawScreenHeader("Main Screen");
		_DrawHeader();
		_ShowOptions();
		_PerformMainMenuOption(_ReadUserOption());
	}
};

