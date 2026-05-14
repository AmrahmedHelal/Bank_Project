#pragma once
#include"clsUser.h"
#include"clsInputValidate.h"
#include"clsScreen.h"
#include"clsMianScreen.h"
#include"Global.h"

class clsLoginScreen :protected clsScreen
{

private:

    static  bool _Login()
    {
		short trails = 3;
		bool loginfaild = false;
		do
		{
			
			if (loginfaild == true)
			{
				trails--;
				system("cls");
				_DrawScreenHeader("\t  Login Screen");
				cout << "Invalid UserName / Password !!\n";
				printf("You have %d Trail(s) to login.\n", trails);
				if (trails == 0)
				{  
					cout << "You are looked After 3 Faild trails\n";
					return false;
				}
			}

			cout << "Enter UserName : "; string Username = "";
			Username = clsInputValidate::ReadString();
			cout << "Enter Password : "; string Passord = "";
			Passord = clsInputValidate::ReadString();

			CurrentUser = clsUser::Find(Username, Passord);

			loginfaild = CurrentUser.IsEmpty();
		} while (loginfaild);

		CurrentUser.RegisterLogin();
			
		clsMainScreen::ShowMainMenue();
		return true;
    }

public:


    static bool ShowLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("\t  Login Screen");
         return _Login();
	

    }


};

