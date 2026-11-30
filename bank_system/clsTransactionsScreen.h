#pragma once
#include <iostream>
#include <vector>
#include "clsScreen.h"
#include "clsMainMenuScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"

using namespace std;

class clsTransactionsScreen : protected clsScreen
{
private:
	static void _DrawHeader() {
		cout << "\n\t\t\t\t=========================================\n";
		cout << "\t\t\t\t\t\t Transactions Menu";
		cout << "\n\t\t\t\t=========================================\n";
	}

	static void _ShowOptions() {
		cout << "\t\t\t\t [1] Deposit\n";
		cout << "\t\t\t\t [2] Withdraw\n";
		cout << "\t\t\t\t [3] Total Balances\n";
		cout << "\t\t\t\t [4] Transfer\n";
		cout << "\t\t\t\t [5] Transfer Log\n";
		cout << "\t\t\t\t [6] Go Back To Main Menu\n";

		cout << "\n\t\t\t\t=========================================\n";
	}

	enum enTransactionsMenuOptions {
		eDeposit = 1, eWithdraw = 2,
		eShowTotalBalances = 3,eTransfer = 4,enTransferLog = 5, eGoToMainMenu = 6
	};

	static enTransactionsMenuOptions _ReadUserOption() {
		cout << "Enter what do you want to do? [1 - 6] ";
		short Option = clsInputValidate::ReadNumberBetween<int>
		(1, 6, "Enter a valid number between [1 - 6] ");
		return (enTransactionsMenuOptions)Option;
	}

	static void _GoToTransactionsMenu() {
		cout << "Press any key to go back to transactions menu...";
		system("pause>0");
		ShowTransactionsMenuScreen();
	}

	static void _Deposit() {
		clsDepositScreen::ShowDepositScreen();

	}

	static void _Withdraw() {
		clsWithdrawScreen::ShowWithdrawScreen();
	}

	static void _ShowTotalBalances() {
		clsTotalBalancesScreen::ShowTotalBalancesScreen();

	}

	static void _Transfer() {
		//cout << "Transfer operation goes here\n";
		clsTransferScreen::ShowTransferScreen();
	}

	static void _TransferLog() {
		//cout << "\nTransfer log code goes here\n";
		clsTransferLogScreen::ShowTransferLogScreen();
	}

	static void _PerformUserOption(enTransactionsMenuOptions Option) {
		switch (Option) {
		case enTransactionsMenuOptions::eDeposit:
			system("cls");
			_Deposit();
			_GoToTransactionsMenu();
			break;
		case enTransactionsMenuOptions::eWithdraw:
			system("cls");
			_Withdraw();
			_GoToTransactionsMenu();
			break;
		case enTransactionsMenuOptions::eShowTotalBalances:
			system("cls");
			_ShowTotalBalances();
			_GoToTransactionsMenu();
			break;
		case enTransactionsMenuOptions::eTransfer:
			system("cls");
			_Transfer();
			_GoToTransactionsMenu();
			break;
		case enTransactionsMenuOptions::enTransferLog:
			system("cls");
			_TransferLog();
			_GoToTransactionsMenu();
			break;
		case enTransactionsMenuOptions::eGoToMainMenu:
			break;
			// do nothing here, main menu will handle it.
		}
	}
public:
	static void ShowTransactionsMenuScreen() {
		system("cls");
		_DrawScreenHeader("Transactions Screen");
		_DrawHeader();
		_ShowOptions();
		_PerformUserOption(_ReadUserOption());
	}
};

