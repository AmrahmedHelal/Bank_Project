#pragma once
#include <iostream>
#include<iomanip>
#include"Global.h"
using namespace std;

class clsScreen
{

protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
       
        cout << "\t\t\t\t\t______________________________________";
        cout << "\n\n\t\t\t\t\t  " << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }
        cout << "\n\t\t\t\t\t______________________________________\n\n";
        string currentuser = (CurrentUser.UserName == "") ? " Not Signed Yet": CurrentUser.UserName;
        cout << "\t\t\t\t\tUser :" << currentuser <<"\n";
        cout << "\t\t\t\t\tDate : "<<clsDate::DateToString(clsDate("22/10/2024")) << "\n";

    }

    static bool CheckAccessRights(clsUser::enPermissions Permission)
    {

        if (!CurrentUser.CheckAccessPermission(Permission))
        {
            cout << "\t\t\t\t\t______________________________________";
            cout << "\n\n\t\t\t\t\t  Access Denied! Contact your Admin.";
            cout << "\n\t\t\t\t\t______________________________________\n\n";
            return false;
        }
        else
        {
            return true;
        }

    }
};

