#pragma once
#include"clsUser.h"
#include <iostream>
#include "clsScreen.h"
#include <vector>
#include"clsInputValidate.h"
using namespace std;

class clsDeleteUserScreen :protected clsScreen
{
private:
    static void _PrintUser(clsUser User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUser Name   : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________\n";

    }

public :



    static void ShowDeleteScreen()
    {
        _DrawScreenHeader("\t   Delete User Screen");

        cout << "Enter UserName ";
        string UserName = "";
        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "UserName isn't exist ,choose anthor one \n ";
            UserName = clsInputValidate::ReadString();
        }

         clsUser User= clsUser::Find(UserName);
         _PrintUser(User);

      cout << "Are u sure you want to delete this User y/n?  ";
      char c;
      cin >> c;
      if (tolower(c) == 'y')
      {

          if (User.Delete())
          {
              cout << "\nClient Deleted Successfully :-)\n";

              _PrintUser(User);
          }
          else
          {
              cout << "\nError USer Was not Deleted\n";

          }


      }
    }

};

