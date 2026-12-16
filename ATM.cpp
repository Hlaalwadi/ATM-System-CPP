#include <string>
#include <iostream>
#include <cctype>
#include <vector>
#include <fstream>
#include <iomanip>



using namespace std;


const string ClientFile = "MyClients.text";


struct stClient
{

	string account_number = "";
	string pinCode = "";
	string Name = "";
	string phone = "";
	double account_Balance = 0;

};


stClient CurrentCLient;
bool is_My_Client(string AccNum, stClient& Client);

vector <string> Split(string str, string delim = "#//#")
{
	vector <string> Sentence;

	string token;
	size_t pos = 0;

	while ((pos = str.find(delim)) != std::string::npos)
	{

		token = str.substr(0, pos);
		Sentence.push_back(token);
		str.erase(0, pos + delim.length());

	}

	if (str != "")
	{
		Sentence.push_back(str);
	}


	return Sentence;

}

stClient ClientLine_TO_data(string str)
{

	vector <string> Vstr = Split(str);

	stClient stClient;
	string data = "";

	stClient.account_number = Vstr[0];
	stClient.pinCode = Vstr[1];
	stClient.Name = Vstr[2];
	stClient.phone = Vstr[3];
	stClient.account_Balance = stod(Vstr[4]);

	return stClient;

}

vector <stClient> GetClientFile_Content(string file)
{
	vector <stClient> vUsers;
	fstream File;

	File.open(file, ios::in);




	if (File.is_open())
	{

		stClient User;
		string line;


		while (getline(File, line))
		{

			if (line.empty())
				continue;

			if (Split(line).size() < 5)
				continue;

			User = ClientLine_TO_data(line);
			vUsers.push_back(User);

		}


		File.close();
	}


	return vUsers;

}


string My_ClientData_TO_line(stClient stData, string delim = "#//#")
{

	string str = "";

	str += stData.account_number + delim;
	str += stData.pinCode + delim;
	str += stData.Name + delim;
	str += stData.phone + delim;
	str += to_string(stData.account_Balance);


	return str;
}
vector <stClient> SaveMyClientsDataToFile(string fileName, vector <stClient> vClients)
{

	fstream file;
	file.open(fileName, ios::out);


	string dataline;

	if (file.is_open())
	{
		for (stClient C : vClients)
		{


			dataline = My_ClientData_TO_line(C);
			file << dataline << endl;



		}


		file.close();

	}


	return vClients;

}


bool Update_My_Client(vector <stClient>& stClients, string Acc)
{

	char A = 'n';
	stClient Client;


	if (is_My_Client(Acc, Client))
	{


		for (stClient& C : stClients)
		{
			if (C.account_number == Acc)
			{
				C.account_Balance = CurrentCLient.account_Balance;
				break;

			}

		}


		SaveMyClientsDataToFile(ClientFile, stClients);

		stClients = GetClientFile_Content(ClientFile);


		cout << "\n\nClient updated succefully ";
		return true;




	}
	else
	{

		cout << "\n\nClient is not found ";
		return false;

	}

	return false;

}


bool is_My_Client(string AccNum, stClient& Client)
{

	vector <stClient> Clients = GetClientFile_Content(ClientFile);

	for (stClient Cl : Clients)
	{
		if (Cl.account_number == AccNum)
		{
			Client = Cl;
			return true;

		}


	}

	return false;

}

bool FindMyClientByUsernameAndPassword(string UserName, string password, stClient& Client)
{


	vector <stClient> vCl = GetClientFile_Content(ClientFile);


	for (stClient C : vCl)
	{

		if (C.account_number == UserName && C.pinCode == password)
		{
			Client = C;
			return true;

		}



	}

	return false;

}



bool LoadMyClientInfo(string UserName, string Password)
{
	if (FindMyClientByUsernameAndPassword(UserName, Password, CurrentCLient))
		return true;
	else
		return false;
}

enum class enAtmOptions
{
	QuickWithdraw = 1, Withdraw = 2, Deposit = 3, ShowBalance = 4, Logout = 5
};


void ATM_menu();
void ClientLogin();
void QuickWithdrawScreen();
void WithdrawScreen();
void QuickWithdraw(short Amount);


short AskForOrderInRange(short From, short To)
{
	short Order;

	do {

		cout << "\nPlease select what you Wish ? [" << From << "-" << To << "]";
		cin >> Order;

	} while (Order < From || Order > To);

	return Order;

}

short GetQuickWithdrawAmount(short option)
{
	switch (option)
	{
	case 1: return 50;
	case 2: return 100;
	case 3: return 200;
	case 4: return 400;
	case 5: return 600;
	case 6: return 800;
	case 7: return 1000;
	default: return 0;
	}
}

void QuickWithdraw(short Amount)
{

	if (CurrentCLient.account_Balance >= Amount)
	{
		CurrentCLient.account_Balance = CurrentCLient.account_Balance - Amount;
	}
	else {
		cout << "The amount Exceeds the limit ...\n";
		cout << "\n\nPress any key to go back to Withdraw screen...\n";
		system("pause>0");
		QuickWithdrawScreen();
	}


}

void Withdraw()
{

	short Amount = -1;

	while (Amount < 0)
	{
		cout << "\nPlease enter the Amount you wish to withdraw: ";
		cin >> Amount;
	}




	if (CurrentCLient.account_Balance >= Amount)
	{
		CurrentCLient.account_Balance = CurrentCLient.account_Balance - Amount;
	}
	else {
		cout << "The amount Exceeds the limit ...\n";
		cout << "\n\nPress any key to go back to withdraw ...\n";
		system("pause>0");
		WithdrawScreen();
	}




}

void WithdrawScreen()
{
	cout << "======================================\n";
	cout << "\t\tWithdraw Screen\n";
	cout << "======================================\n";

	Withdraw();

	vector <stClient> vClients = GetClientFile_Content(ClientFile);

	Update_My_Client(vClients, CurrentCLient.account_number);


}

void QuickWithdrawScreen()
{
	cout << "======================================\n";
	cout << "\t\tQuick Withdraw Screen\n";
	cout << "======================================\n";


	cout << left << setw(12) << "[1] 50" << setw(12) << "[2] 100" << "\n";
	cout << left << setw(12) << "[3] 200" << setw(12) << "[4] 400" << "\n";
	cout << left << setw(12) << "[5] 600" << setw(12) << "[6] 800" << "\n";
	cout << left << setw(12) << "[7] 1000" << setw(12) << "[8] EXIT" << "\n";

	cout << "======================================\n";

	short Choice = AskForOrderInRange(1, 8);

	if (Choice == 8)
		return;

	QuickWithdraw(GetQuickWithdrawAmount(Choice));

	vector <stClient> vClients = GetClientFile_Content(ClientFile);

	Update_My_Client(vClients, CurrentCLient.account_number);



}


void Deposit()
{
	cout << "======================================\n";
	cout << "\t\tDeposit Screen\n";
	cout << "======================================\n";

	short Amount = -1;


	while (Amount % 5 != 0 || Amount < 0)
	{
		cout << "\nPlease enter the Amount you wish to Deposit and it must be a multiple of 5: ";
		cin >> Amount;
	}

	CurrentCLient.account_Balance += Amount;

	vector <stClient> vClients = GetClientFile_Content(ClientFile);

	Update_My_Client(vClients, CurrentCLient.account_number);


}


void ShowBalance()
{
	cout << "======================================\n";
	cout << "\t\tShow Balance\n";
	cout << "======================================\n";


	cout << CurrentCLient.account_Balance;


}





void PreformOption(enAtmOptions OP)
{
	switch (OP)
	{
	case enAtmOptions::QuickWithdraw:
		system("cls");

		QuickWithdrawScreen();
		system("Pause>0");
		ATM_menu();
		break;
	case enAtmOptions::Withdraw:
		system("cls");

		WithdrawScreen();
		system("pause>0");
		ATM_menu();
		break;
	case enAtmOptions::Deposit:
		system("cls");

		Deposit();
		system("pause>0");
		ATM_menu();
		break;
	case enAtmOptions::ShowBalance:
		system("cls");

		ShowBalance();
		system("pause>0");
		ATM_menu();
		break;
	case enAtmOptions::Logout:
		system("cls");

		ClientLogin();
		break;



	}


}




void ATM_menu()
{

	system("cls");


	cout << "======================================\n";
	cout << "\t\tATM menue\n";
	cout << "======================================\n";


	cout << "\t[1] Quick Withdraw \n";
	cout << "\t[2] Withdraw\n";
	cout << "\t[3] Deposit\n";
	cout << "\t[4] Show Balance\n";
	cout << "\t[5]Logout\n";

	cout << "======================================\n";

	PreformOption((enAtmOptions)AskForOrderInRange(1, 5));

}


void ClientLogin()
{

	bool loginFalied = false;

	string UserName, Password;

	do
	{
		cout << "\n-----------------------------------------\n";
		cout << "\tLogin Screen";
		cout << "\n-----------------------------------------\n";

		if (loginFalied)
		{
			cout << "Invalid USerName/Password!!\n";
		}

		cout << "Enter Username : ";
		cin >> UserName;

		cout << "Enter Password : ";
		cin >> Password;
		loginFalied = !(LoadMyClientInfo(UserName, Password));


	} while (loginFalied);

	ATM_menu();


}



int main()
{
	ClientLogin();
}