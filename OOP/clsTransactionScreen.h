#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include <vector>
#include<iomanip>
#include"clsInputValidate.h"
#include"clsDepositeScreen.h"
#include"clsWithdraw.h"
#include"clsTotalBalance.h"
#include"clsTransferScreen.h"
#include"clstransferlogScreen.h"
using namespace std;

 class clsTransactionsScreen :protected clsScreen
 {


    private:
        enum enTransactionsMenueOptions {
            eDeposit = 1, eWithdraw = 2,
            eShowTotalBalance = 3,eTransfare=4 ,eeTransfareLog=5,eShowMainMenue = 6
        };

        static short ReadTransactionsMenueOption()
        {
            cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
            short Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "Enter Number between 1 to 5? ");
            return Choice;
        }


        static void _ShowDepositScreen()
        {
            clsDepositeScreen::ShowDepositeScreen();
        }

        static void _ShowWithdrawScreen()
        {
          clsWithdraw::ShowWithdrawScreen();
        }

        static void _ShowTotalBalancesScreen()
        {
            clsTotalBalancesScreen::ShowTotalBalances();
        }    
        static void _ShowTransferScreen()
        {
            clsTransferScreen::ShowTransferScreen();
          
        }
        static void _ShowTransferLogScreen()
        {
            clstransferlogScreen::ShowTransferLogScreen();
        }

        static void _GoBackToTransactionsMenue()
        {
            cout << "\n\nPress any key to go back to Transactions Menue...";
            system("pause>0");
            ShowTransactionsMenue();

        }

        static void _PerformTransactionsMenueOption(enTransactionsMenueOptions TransactionsMenueOption)
        {
            switch (TransactionsMenueOption)
            {
            case enTransactionsMenueOptions::eDeposit:
            {
                system("cls");
                _ShowDepositScreen();
                _GoBackToTransactionsMenue();
                break;
            }

            case enTransactionsMenueOptions::eWithdraw:
            {
                system("cls");
                _ShowWithdrawScreen();
                _GoBackToTransactionsMenue();
                break;
            }

            case enTransactionsMenueOptions::eShowTotalBalance:
            {
                system("cls");
                _ShowTotalBalancesScreen();
                _GoBackToTransactionsMenue();
                break;
            }
            case enTransactionsMenueOptions::eTransfare:
            {
              
                system("cls");
                _ShowTransferScreen();
                _GoBackToTransactionsMenue();
                break;
            
            }
            case enTransactionsMenueOptions::eeTransfareLog:
            {
                system("cls");
                _ShowTransferLogScreen();
                _GoBackToTransactionsMenue();
                break;
            
            
            }
            case enTransactionsMenueOptions::eShowMainMenue:
            {
                //do nothing here the main screen will handle it :-) ;
            }
            }


        }



    public:


        static void ShowTransactionsMenue()
        {
            
            system("cls");
            if (!CheckAccessRights(clsUser::enPermissions::pTranactions))
            {
                return;
            }

            
            _DrawScreenHeader("\t  Transactions Screen");

            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t\t  Transactions Menue\n";
            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t[1] Deposit.\n";
            cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
            cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
            cout << setw(37) << left << "" << "\t[4] Transfer.\n";
            cout << setw(37) << left << "" << "\t[5] Transfer Log.\n";
            cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
            cout << setw(37) << left << "" << "===========================================\n";

            _PerformTransactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
        }

};

