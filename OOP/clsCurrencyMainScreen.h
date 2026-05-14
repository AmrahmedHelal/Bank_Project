#pragma once
#include"clsScreen.h"
#include"clsInputValidate.h"

#include"clsCurrenciesListScreen.h"
#include"clsFindCurrency.h"
#include"clsUpdateCurrency.h"
#include"clsCurrencyClaculator.h"

class clsCurrencyMainScreen:protected clsScreen
{
private:
	enum enCurrenciesMainMenueOptions {
		eShowCurrenciesList = 1, eFindCurrency = 2, eUpdateCurrency = 3,
		eCurrencyCalculator =4, eMainMenu = 5
	};
    static short _ReadCurrencyMenuOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "Enter Number between 1 to 5? ");
        return Choice;
    }

    static void _GoBackToCurrenciesMenue()
    {
        cout << "\n\nPress any key to go back to Currencies Menue...";
        system("pause>0");
        ShowCurrenciesMenue();
    }

    static void _ShowCurrenciesListScreen()
    {
        clsCurrenciesListScreen::ShowCurrenciesListScreen();
    }

    static void _ShowFindCurrencyScreen()
    {
        clsFindCurrencyScreen::ShowFindCurrencyScreen();

    }

    static void _ShowUpdateCurrencyRateScreen()
    {
        clsUpdateCurrency::ShowUpdateCurrency();
    }

    static void _ShowCurrencyCalculatorScreen()
    {
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();

    }

    static void _PerformCurrenciesMainMenueOptions(enCurrenciesMainMenueOptions CurrenciesMainMenueOptions)
    {

        switch (CurrenciesMainMenueOptions)
        {
        case enCurrenciesMainMenueOptions::eShowCurrenciesList:
        {
            system("cls");
            _ShowCurrenciesListScreen();
            _GoBackToCurrenciesMenue();
            break;
        }

        case enCurrenciesMainMenueOptions::eFindCurrency:
        {
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrenciesMenue();
            break;
        }

        case enCurrenciesMainMenueOptions::eUpdateCurrency:
        {
            system("cls");
            _ShowUpdateCurrencyRateScreen();
            _GoBackToCurrenciesMenue();
            break;
        }

        case enCurrenciesMainMenueOptions::eCurrencyCalculator:
        {
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrenciesMenue();
            break;
        }

        case enCurrenciesMainMenueOptions::eMainMenu:
        {
            //do nothing here the main screen will handle it :-) ;
        }
        }

    }

public:
	static void ShowCurrenciesMenue()
	{
        system("cls");
        _DrawScreenHeader("\t\tCurrency Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tCurrency Screen\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] ShowCurrenciesList.\n";
        cout << setw(37) << left << "" << "\t[2] FindCurrency.\n";
        cout << setw(37) << left << "" << "\t[3] UpdateCurrency.\n";
        cout << setw(37) << left << "" << "\t[4] CurrencyCalculator.\n";
        cout << setw(37) << left << "" << "\t[5] MainMenu.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformCurrenciesMainMenueOptions((enCurrenciesMainMenueOptions)_ReadCurrencyMenuOption());
	
	}
};

