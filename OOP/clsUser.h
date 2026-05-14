#pragma once
#include<iostream>
#include<fstream>
#include<vector>
#include"clsString.h"
#include"clsPerson.h"
#include"clsDate.h"
#include"clsUtil.h"
using namespace std;

class clsUser:public clsPerson
{
private:
	string _UserName;
	string _Password;
	int _Permissions;
	bool _MarkedforDelete = false;

	struct stLoginRegister;
	static stLoginRegister _PerparLoginstruct(string line)
	{
		stLoginRegister stlogin;
		vector<string>vuser = clsString::Split(line, "#//#");
		stlogin.DateTime = vuser[0];
		stlogin.UserName = vuser[1];
		stlogin.Password = clsUtil::DecryptText(vuser[2]);
		stlogin.Permissions = stoi(vuser[3]);

		return stlogin;

	}


	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2, DeleteMode = 3 };
	enMode _Mode;

	static clsUser _ConvertLinetoUserObject(string line, string seperator = "#//#")
	{
		vector<string>vUserData = clsString::Split(line, seperator);

		return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2],vUserData[3], vUserData[4],clsUtil::DecryptText( vUserData[5]), stoi(vUserData[6]) );
	}

	static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#")
	{


		string UserRecord = "";
		UserRecord += User.FirstName + Seperator;
		UserRecord += User.LastName + Seperator;
		UserRecord += User.Email + Seperator;
		UserRecord += User.Phone + Seperator;
		UserRecord += User.UserName + Seperator;
		UserRecord +=  clsUtil::EncryptText(User.Password) + Seperator;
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

	static void _SaveUsersDataToFile(vector <clsUser> Vuser)
	{

		fstream MyFile;
		MyFile.open("Users.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsUser& C : Vuser)
			{
				if (C._MarkedforDelete == false)
				{
					DataLine = _ConverUserObjectToLine(C);
					MyFile << DataLine << endl;
				}
			}

			MyFile.close();

		}

	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0 );
	}


	void _Update()
	{
		vector <clsUser> _vClients;
		_vClients = _LoadUsersDataFromFile();

		for (clsUser& C : _vClients)
		{
			if (C._UserName == _UserName)
			{
				C = *this;
				break;
			}

		}

		_SaveUsersDataToFile(_vClients);

	}
	void _AddNew()
	{
		_AddDataLineToFile(_ConverUserObjectToLine(*this));
	}

	string	_PrepareLogInRecord(string Seperator = "#//#")
	{
		string LoginRecord = "";
		LoginRecord += clsDate::GetSystemDateTimeString() + Seperator;
		LoginRecord += UserName + Seperator;
		LoginRecord += clsUtil::EncryptText(Password) + Seperator;
		LoginRecord += to_string(Permissions);
		return LoginRecord;
	}



public :

	struct stLoginRegister
	{
		string DateTime;
		string UserName;
		string Password;
		int Permissions;
	};

	static vector<stLoginRegister> GetLoginRegisterList()
	{
		fstream file; string line; vector<stLoginRegister>Vusers;
		file.open("LoginsRegister.txt", ios::in);
		while (file.is_open())
		{

			while (getline(file,line))
			{
				stLoginRegister record = _PerparLoginstruct(line);
				Vusers.push_back(record);
			}
			file.close();

		}
		return Vusers;
	}

	enum enPermissions {
		eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
		pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64,pCurrencyExchange=128
	};
	clsUser(enMode Mode, string FirstName, string LastName, string Phone, string Email, string UserName, string Password, int Permissions) :
		clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;

	}
	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	bool MarkedForDeleted()
	{
		return _MarkedforDelete;
	}

	string GetUserName()
	{
		return _UserName;
	}

	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}

	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;

	void SetPassword(string Password)
	{
		_Password = Password;
	}

	string GetPassword()
	{
		return _Password;
	}
	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	void SetPermissions(int Permissions)
	{
		_Permissions = Permissions;
	}

	int GetPermissions()
	{
		return _Permissions;
	}
	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

	static clsUser Find(string username)
	{
		vector<clsUser>vUsers = _LoadUsersDataFromFile();
		for (clsUser& U : vUsers)
		{
			if (U.UserName == username)
			{
				return U;
			}
		}
	
		return _GetEmptyUserObject();
	}
	static clsUser Find(string username,string passeord)
	{
		vector<clsUser>vUsers = _LoadUsersDataFromFile();
		for (clsUser& U : vUsers)
		{
			if (U.UserName == username&&U.Password==passeord)
			{
				return U;
			}
		}

		return _GetEmptyUserObject();
	}


	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };

	enSaveResults Save()
	{

		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			if (IsEmpty())
			{
				return enSaveResults::svFaildEmptyObject;
			}
		}

		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResults::svSucceeded;

			break;
		}

		case enMode::AddNewMode:
		{
			//This will add new record to file or database
			if (clsUser::IsUserExist(_UserName))
			{
				return enSaveResults::svFaildUserExists;
			}
			else
			{
				_AddNew();
				//We need to set the mode to update after add new
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}

			break;
		}
		}

	}

	static bool IsUserExist(string UserName)
	{

		clsUser User = clsUser::Find(UserName);
		return (!User.IsEmpty());
	}

	bool Delete()
	{
		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : _vUsers)
		{
			if (U.UserName == _UserName)
			{
				U._MarkedforDelete = true;
				break;
			}

		}

		_SaveUsersDataToFile(_vUsers);

		*this = _GetEmptyUserObject();

		return true;

	}

	static clsUser GetAddNewUserObject(string UserName)
	{
		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}

	static vector <clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	bool CheckAccessPermission(enPermissions Permission)
	{
		if (this->Permissions == enPermissions::eAll)
			return true;

		if ((Permission & this->Permissions) == Permission)
			return true;
		else
			return false;

	}

    void RegisterLogin()
	{
		fstream File; string line= _PrepareLogInRecord();
		File.open("LoginsRegister.txt", ios::out | ios::app);
		while (File.is_open())
		{
			File << line << endl;
			File.close();
		}


	}
};

