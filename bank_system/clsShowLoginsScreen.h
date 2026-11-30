#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"

using namespace std;

class clsShowLoginsScreen :protected clsScreen
{
private:
	static  vector <clsUser::stLoginDataRecord> _LoadLoginsDataFromFile()
	{
		vector <clsUser::stLoginDataRecord> Logins;
		fstream MyFile;
		MyFile.open("Logins.txt", ios::in);//read Mode
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				Logins.push_back(clsUser::_ConvertLineToLoginDataRecord(Line));
			}
			MyFile.close();
		}
		return Logins;
	}
	static void PrintLoginDataLine(clsUser::stLoginDataRecord LoginDataRecord)

	{
		cout << "\t| " << setw(25) << left << LoginDataRecord.DateTime;
		cout << "| " << setw(20) << left << LoginDataRecord.Username;
		cout << "| " << setw(12) << left << LoginDataRecord.Password;
		cout << "| " << setw(20) << left << LoginDataRecord.Permissions;

	}

public:
	static void ShowLoginsScreen() {
		_DrawScreenHeader("Show Logins Screen");
		vector<clsUser::stLoginDataRecord > Logins = _LoadLoginsDataFromFile();
		cout << "\n\t\t\t\t\tLogins Data List (" << Logins.size() << ") Login(s).";
		cout << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		cout << "\t| " << left << setw(25) << "Date/Time";
		cout << "| " << left << setw(20) << "Username";
		cout << "| " << left << setw(12) << "Password";
		cout << "| " << left << setw(20) << "Permissions";
		cout << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		if (Logins.size() == 0)
			cout << "\t\t\t\tNo logins data Available In the System!";
		else
			for (clsUser::stLoginDataRecord& Login : Logins)
			{
				PrintLoginDataLine(Login);
				cout << endl;
			}

		cout << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

	}

};

