#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsDate.h"
#include "clsUtil.h"
#include <vector>
#include <fstream>

class clsUser : public clsPerson
{
private:
	enum enMode { eEmptyMode, eUpdateMode, eAddNewUserMode };
	enMode _Mode;
	string _Username;
	string _Password;
	short _Permissions;

	bool _MarkedForDelete = false;

	static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#")
	{
		vector<string> vUserData;
		vUserData = clsString::SplitString(Line, Seperator);

		return clsUser(enMode::eUpdateMode, vUserData[0], vUserData[1], vUserData[2],
			vUserData[3], vUserData[4], clsUtil::DecryptText(vUserData[5], 5), stoi(vUserData[6]));

	}
	static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#")
	{

		string UserRecord = "";
		UserRecord += User.FirstName + Seperator;
		UserRecord += User.LastName + Seperator;
		UserRecord += User.Email + Seperator;
		UserRecord += User.Phone + Seperator;
		UserRecord += User.Username + Seperator;
		UserRecord += clsUtil::EncryptText(User.Password,5) + Seperator;
		UserRecord += to_string(User.Permissions);

		return UserRecord;

	}

	static  vector <clsUser> _LoadUsersDataFromFile()
	{

		vector <clsUser> vUsers;

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLinetoUserObject(Line);
				vUsers.push_back(User);
			}

			MyFile.close();

		}

		return vUsers;

	}
	static void _SaveUsersDataToFile(vector <clsUser> vUsers)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out);//overwrite
		string DataLine;
		if (MyFile.is_open())
		{
			for (clsUser U : vUsers)
			{
				if (U.getMarkedForDeleted() == false)
				{
					//we only write records that are not marked for delete.  
					DataLine = _ConverUserObjectToLine(U);
					MyFile << DataLine << endl;

				}

			}

			MyFile.close();

		}

	}

	void _Update()
	{
		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : _vUsers)
		{
			if (U.Username == Username)
			{
				U = *this;
				break;
			}

		}

		_SaveUsersDataToFile(_vUsers);

	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConverUserObjectToLine(*this));
	}

	void _AddDataLineToFile(string  stDataLine, string FileName = "Users.txt")
	{
		fstream MyFile;
		MyFile.open(FileName, ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::eEmptyMode, "", "", "", "", "", "", 0);
	}

public:
	clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string Username, string Password, short Permissions) :clsPerson(FirstName, LastName, Email, Phone) {
		_Mode = Mode;
		_Username = Username;
		_Password = Password;
		_Permissions = Permissions;
	}

	static struct stLoginDataRecord {
		string DateTime;
		string Username;
		string Password;
		short Permissions;
	};

	static string _ConvertLoginDataRecordToLine(stLoginDataRecord Record, string Delim = "#//#") {
		return Record.DateTime + Delim + Record.Username + Delim + clsUtil::EncryptText(Record.Password, 5) + Delim + to_string(Record.Permissions);
	}

	static stLoginDataRecord _ConvertLineToLoginDataRecord(string Line) {
		stLoginDataRecord Record;
		vector<string> SplittedStr = clsString::SplitString(Line, "#//#");
		Record.DateTime = SplittedStr[0];
		Record.Username = SplittedStr[1];
		Record.Password = clsUtil::DecryptText(SplittedStr[2], 5);
		Record.Permissions = stoi(SplittedStr[3]);
		return Record;
	}

	void RegisterLoginDataInFile() {
		stLoginDataRecord UserRecord;
		UserRecord.DateTime = clsDate::GetDateTimeString();
		UserRecord.Username = _Username;
		UserRecord.Password = _Password;
		UserRecord.Permissions = _Permissions;
		_AddDataLineToFile(_ConvertLoginDataRecordToLine(UserRecord), "Logins.txt");
	}

	enum enPermissions {
		eAll = -1, eShowClientsList = 1, eAddNewClient = 2,
		eDeleteClient = 4, eUpdateClient = 8, eFindClient = 16, eTransactions = 32, eManageUsers = 64,
		eShowLoginsScreen = 128
	};

	bool IsEmpty() {
		return _Mode == enMode::eEmptyMode;
	}

	bool getMarkedForDeleted()
	{
		return _MarkedForDelete;
	}

	string getUsername()
	{
		return _Username;
	}
	void setUsername(string Username)
	{
		_Username = Username;
	}
	__declspec(property(get = getUsername, put = setUsername)) string Username;

	void setPassword(string Password)
	{
		_Password = Password;
	}
	string getPassword()
	{
		return _Password;
	}
	__declspec(property(get = getPassword, put = setPassword)) string Password;

	void setPermissions(int Permissions)
	{
		_Permissions = Permissions;
	}
	int getPermissions()
	{
		return _Permissions;
	}
	__declspec(property(get = getPermissions, put = setPermissions)) int Permissions;


	static clsUser Find(string Username)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLinetoUserObject(Line);
				if (User.Username == Username)
				{
					MyFile.close();
					return User;
				}
			}

			MyFile.close();

		}

		return _GetEmptyUserObject();
	}

	static clsUser Find(string Username, string Password)
	{

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLinetoUserObject(Line);
				if (User.Username == Username && User.Password == Password)
				{
					MyFile.close();
					return User;
				}

			}

			MyFile.close();

		}
		return _GetEmptyUserObject();
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };

	enSaveResults Save()
	{

		switch (_Mode)
		{
		case enMode::eEmptyMode:
		{
			if (IsEmpty())
			{
				return enSaveResults::svFaildEmptyObject;
			}
			break;
		}

		case enMode::eUpdateMode:
		{
			_Update();
			return enSaveResults::svSucceeded;

			break;
		}

		case enMode::eAddNewUserMode:
		{
			//This will add new record to file or database
			if (clsUser::DoesUserExist(_Username))
			{
				return enSaveResults::svFaildUserExists;
			}
			else
			{
				_AddNew();
				//We need to set the mode to update after add new
				_Mode = enMode::eUpdateMode;
				return enSaveResults::svSucceeded;
			}

			break;
		}
		}

	}

	bool CheckAccessPermission(enPermissions Permission) {
		if (this->Permissions == enPermissions::eAll) {
			return true;
		}
		if ((this->Permissions & Permission) == Permission) {
			return true;
		}
		return false;
	}

	static bool DoesUserExist(string Username)
	{

		clsUser User = clsUser::Find(Username);
		return (!User.IsEmpty());
	}

	bool Delete()
	{
		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : _vUsers)
		{
			if (U.Username == _Username)
			{
				U._MarkedForDelete = true;
				break;
			}

		}

		_SaveUsersDataToFile(_vUsers);

		*this = _GetEmptyUserObject();

		return true;

	}

	static clsUser GetAddNewUserObject(string Username)
	{
		return clsUser(enMode::eAddNewUserMode, "", "", "", "", Username, "", 0);
	}

	static vector <clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

};

