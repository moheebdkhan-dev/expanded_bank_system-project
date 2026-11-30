#pragma once
#include "clsScreen.h"

class clsTransferLogScreen :
	protected clsScreen
{
private:

	static void _PrintTransferRecordLine(clsBankClient::stTransferDataRecord Transfer)
	{

		cout << "| " << left << setw(23) << Transfer.DateTime;
		cout << "| " << left << setw(14) << Transfer.SrcAccNumber;
		cout << "| " << left << setw(14) << Transfer.DestAccNumber;
		cout << "| " << left << setw(8) << Transfer.AmountOfTransfer;
		cout << "| " << left << setw(14) << Transfer.NewBalanceOfSrcClient;
		cout << "| " << left << setw(14) << Transfer.NewBalanceOfDestClient;
		cout << "| " << left << setw(16) << Transfer.Username;
	}



public:
	static void ShowTransferLogScreen() {
		_DrawScreenHeader("Transfer Log Screen");
		vector<clsBankClient::stTransferDataRecord> vTransferLog = clsBankClient::_LoadTransferLogFromFile();

		cout << "\n\t\t\t\t\tTransfers Logs List (" << vTransferLog.size() << ") Transfer(s).";
		cout << "\n_______________________________________________________";
		cout << "_______________________________________________________________\n";
		cout << "\n| " << left << setw(23) << "Date/Time";
		cout << "| " << left << setw(14) << "s.Acc Number";
		cout << "| " << left << setw(14) << "d.Acc Number";
		cout << "| " << left << setw(8) << "Amount";
		cout << "| " << left << setw(14) << "s.New Balance";
		cout << "| " << left << setw(14) << "d.New Balance";
		cout << "| " << left << setw(16) << "User";
		cout << "\n_______________________________________________________";
		cout << "_______________________________________________________________\n\n";

		if (vTransferLog.empty()) {
			cout << "\nNo Transfer Log Available In the System!\n";
		}
		else {
			for (clsBankClient::stTransferDataRecord Record : vTransferLog) {
				_PrintTransferRecordLine(Record);
				cout << endl;
			}
			cout << "\n_______________________________________________________";
			cout << "_______________________________________________________________\n" << endl;
		}
	}
};

