#pragma once
#include"clsUser.h"
#include"clsScreen.h"
class clsLoginRegisterScreen:protected clsScreen
{
private:

	static void _PrintUserRecordLine(clsUser::stLoginRegister User)
	{
     cout << setw(8) << left << "" << "| " << left << setw(25) <<User.DateTime;
	 cout << "| " << setw(20) << left << User.UserName;
	 cout << "| " << setw(20) << left << User.Password;
	 cout << "| " << setw(15) << left << User.Permissions;
	
	}

public :
	static void ShowLoginRegisterScreen()
	{
		system("cls");
		
		vector<clsUser::stLoginRegister> vUsers =clsUser::GetLoginRegisterList();
		string Title = "\t  User List Screen";
		string SubTitle = "\t    (" + to_string(vUsers.size()) + ") Client(s).";

		_DrawScreenHeader(Title, SubTitle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "______________________________________________\n" << endl;
		cout << setw(8) << left << "" << "| " << left << setw(25) << "Date/Time";
		cout << "| " << left << setw(20) << "UserName";
		cout << "| " << left << setw(20) << "Password";
		cout << "| " << left << setw(15) << "Permissions";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "______________________________________________\n" << endl;

		if (vUsers.size() == 0)
		{
			cout << "\t\t\t\tNo Logins Available In the System!";
		}
		else
		{
			for (clsUser::stLoginRegister& l : vUsers)
		    {
			 _PrintUserRecordLine(l);
			 cout << endl;
		    }
		
		}
	

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

	}

};

