#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

struct ClientsData
{
	string AccountNumber;
	string PinCode;
	string Name;
	double AccountBalance = 0.0;
	bool MarkForDelete = false; // This field is used to mark records for deletion without immediately removing them from the file
};

ClientsData CurrentClient ;

//const string ClientsFile = "D:\\desktop\\ATM-System\\ATM-System\\Clients.txt";

const string ClientsFile = "Clients.txt";

void GoBackToMainMenu();

void ShowMainMenu();

void GeneratScreen(string Title);

string ReadAccountNumber();

string ReadPinCode();

ClientsData ConvertLinetoRecord(string line, string Seperator = "/##/");

string ConvertRecordToLine(ClientsData Client, string Seperator = "/##/");

vector <string> SplitString(const string& S1, const string& Delim);

vector <ClientsData> LoadClientDataFromFile(string File);

bool FindClientByAccountNumberAndPinCode(string AccountNumber, string PinCode, ClientsData& Client);

void QuickWithdrawScreen();

double AddForBalance(string AccountNumber);	

bool Deposit();

void CheckBalance();

void PerformMainMenuOption();

void Login();

/*				===================  MAIN FUNCTION ===================				*/		

int main()
{
	Login();
}

/*				===================  MAIN FUNCTION ===================				*/



static string TrimString(const string& s)
{
	size_t start = 0;
	size_t end = s.size();

	while (start < end && isspace(static_cast<unsigned char>(s[start]))) ++start;
	while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))) --end;

	return s.substr(start, end - start);
}

void GoBackToMainMenu()
{
	std::cout << "\n\nPress any key to go back to Main Menu...";
	system("pause>0");
}

void ShowMainMenu()
{
	system("cls");
	cout << "=============================================================\n";
	cout << "\t\tManage Menu Screen.\n";
	cout << "=============================================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdraw.\n";
	cout << "\t[3] Deposit.\n";
	cout << "\t[4] Check Balance.\n";
	cout << "\t[5] Logout.\n";
	cout << "=============================================================\n";


}

void GeneratScreen(string Title)
{
	cout << "===============================================\n";
	cout << "\t\t" << Title << "\n";
	cout << "===============================================\n";
}

string ReadAccountNumber()
{
	string AccountNumber;
	cout << "Enter Account Number: ";
	cin >> AccountNumber;
	return AccountNumber;
}

string ReadPinCode()
{
	string PinCode;
	cout << "Enter PinCode : ";
	cin >> PinCode;
	return PinCode;
}

vector<string> SplitString(const string& S1, const string& Delim)
{
	vector<string> vString;
	size_t start = 0;
	size_t pos;
	if (Delim.empty()) {
		vString.push_back(S1);
		return vString;
	}

	while ((pos = S1.find(Delim, start)) != string::npos)
	{
		// push substring even if empty to preserve empty fields between adjacent delimiters
		vString.push_back(S1.substr(start, pos - start));
		start = pos + Delim.length();
	}

	// last token (may be empty)
	vString.push_back(S1.substr(start));
	return vString;
}

ClientsData ConvertLinetoRecord(string Line, string Seperator)
{
	ClientsData Client;
	vector<string> vClientData;
	vClientData = SplitString(Line, Seperator);

	// Trim each field to remove accidental spaces or '\r' characters
	for (auto &field : vClientData)
	{
		field = TrimString(field);
	}

    // Expecting 4 fields: AccountNumber / PinCode / Name / AccountBalance
	// Ensure we have at least 4 fields; preserve empty fields when missing
	if (vClientData.size() < 4) {
		vClientData.resize(4);
	}

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];

	// Safely parse balance from the 4th field (index 3)
	try {
		string balanceStr = (vClientData.size() > 3) ? vClientData[3] : string();
		if (!balanceStr.empty()) {
			Client.AccountBalance = stod(balanceStr);
		}
		else {
			Client.AccountBalance = 0.0;
		}
	}	
	catch (const exception&) {
		Client.AccountBalance = 0.0;
	}

	return Client;
}

string ConvertRecordToLine(ClientsData Client, string Seperator )
{
	string Oneline = "";
	Oneline += Client.AccountNumber + Seperator;
	Oneline += Client.PinCode + Seperator;
	Oneline += Client.Name + Seperator;
	Oneline += to_string(Client.AccountBalance);
	return Oneline;
}

vector <ClientsData> LoadClientDataFromFile(string File)
{
	vector <ClientsData> vClients;
	fstream Myfile;
	Myfile.open(File, ios::in);

	if (Myfile.is_open())
	{
		string line;
		while (getline(Myfile, line))
		{
			if (line.empty()) continue; // تخطي الأسطر الفارغة
			vClients.push_back(ConvertLinetoRecord(line));
		}
		Myfile.close();
	}
	else
	{
		// هذه الرسالة ستخبرك فوراً إذا كانت المشكلة في المسار
		cout << "Error: Could not open file: " << File << endl;
	}

	return vClients;
}

bool FindClientByAccountNumberAndPinCode(string AccountNumber,string PinCode, ClientsData& Client)
{
	vector <ClientsData> vclient = LoadClientDataFromFile(ClientsFile);
	for (ClientsData C : vclient)
	{
		if (C.AccountNumber == AccountNumber)
		{
			if (C.PinCode == PinCode)
			{
				Client = C;
				return true;
			}
		}
	}
	return false;
}

vector <ClientsData> SaveCleintsDataToFile(string FileName, vector<ClientsData> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite
	string DataLine;
	if (MyFile.is_open())
	{
		for (ClientsData C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				//we only write records that are not marked fo delete.
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << std::endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

double AddForBalance(string AccountNumber)
{
	string Answer = "n";
	double deposit = 0;
	cout << "\n\nPlease enter deposit amount? ";
	cin >> deposit;
	cout << "\n\nYou are going to add " << deposit << " to your balance.\n";
	cout << "Are you sure? [Y/N] ";
	cin >> Answer;
	if (Answer == "Y" || Answer == "y")
	{
		return deposit;
		cout << "\n\nDeposit added successfully.\n";
	}
	else
	{
		cout << "\n\nDeposit cancelled.\n";
		return 0;
	}
}

double GetQuickWithdrawAmount(string Option)
{
	double Amount = 0;
	switch (Option[0])
	{
		case '1':
			Amount = 20;
			break;
		case '2':
			Amount = 50;
			break;
		case '3':
			Amount = 100;
			break;
		case '4':
			Amount = 200;
			break;
		case '5':
			Amount = 500;
			break;
		case '6':
			Amount = 1000;
			break;
		default:
			cout << "Invalid Option, Please Try Again.\n";
			break;
	}
	return Amount;
}

double ReadNormalWithdrawAmount()
{
	double Amount = 0;
	cout << "\n\nPlease enter the amount you want to withdraw? ";
	cin >> Amount;
	return Amount;
}

double WithdrawBalanceForQuick(string AccountNumber, double CurrentBalance)
{
	string Answer = "n";
	string Option;
	double Withdraw = 0;
	cout << "Please choose the option of amount you want to withdraw.\n";
	cin >> Option;
	if(Option == "7")
	{
		PerformMainMenuOption();
	}
	else
	{
		Withdraw = GetQuickWithdrawAmount(Option);
	}
	if (CurrentBalance < Withdraw)
	{
		cout << "Your Current Balance is : " << CurrentBalance <<  endl;
		cout << "You cannot withdraw this amount.\n";
		cout << "\n\nInsufficient balance.\n";
		return 0;
	}
	cout << "\n\nYou are going to withdraw " << Withdraw << " from your balance.\n";
	cout << "Are you sure? [Y/N] ";
	cin >> Answer;
	if (Answer == "Y" || Answer == "y")
	{
		cout << "\n\nWithdraw completed successfully.\n";
		return Withdraw;
	}
	else
	{
		cout << "\n\nWithdraw cancelled.\n";
		return 0;
	}
}

double WithdrawBalanceForNormal(string AccountNumber , double CurrentBalance)
{
	string Answer = "n";
	double Withdraw = 0;
	Withdraw = ReadNormalWithdrawAmount();
	if(CurrentBalance < Withdraw)
	{
		cout << "Your Current Balance is : " << CurrentBalance << endl;
		cout << "You cannot withdraw this amount.\n";
		cout << "\n\nInsufficient balance.\n";
		return 0;
	}
	cout << "\n\nYou are going to withdraw " << Withdraw << " from your balance.\n";
	cout << "Are you sure? [Y/N] ";
	cin >> Answer;
	if (Answer == "Y" || Answer == "y")
	{
		cout << "\n\nWithdraw completed successfully.\n";
		return Withdraw;
	}
	else
	{
		cout << "\n\nWithdraw cancelled.\n";
		return 0;
	}
}

static void PrintClientRecord(const ClientsData& Client)
{
	cout << "| " << std::left << std::setw(15) << Client.AccountNumber;
	cout << "| " << std::left << std::setw(10) << Client.PinCode;
	cout << "| " << std::left << std::setw(40) << Client.Name;
	cout << "| " << std::left << std::setw(12) << Client.AccountBalance;
}

void QuickWithdrawScreen()
{
	GeneratScreen("Quick Withdraw Screen");
	cout << endl << "Your Current Balance is : " << CurrentClient.AccountBalance << endl << endl;
	cout << "\n  --- Options Amount ---\n" << endl;
	cout << "| " << left << setw(12) << "[1] 20" << "| " << left << setw(12) << "[2] 50" << " |" << endl;
	cout << "| " << left << setw(12) << "[3] 100" << "| " << left << setw(12) << "[4] 200" << " |" << endl;
	cout << "| " << left << setw(12) << "[5] 500" << "| " << left << setw(12) << "[6] 1000" << " |" << endl;
	cout << "| " << left << setw(15) << "[7] Exit" << endl;
}

void NormalWithdrawScreen()
{
	GeneratScreen("Normal Withdraw Screen");
	cout << endl << "Your Current Balance is : " << CurrentClient.AccountBalance << endl << endl;
}

bool QuickWithdraw()
{
	QuickWithdrawScreen();
	vector <ClientsData> vClients = LoadClientDataFromFile(ClientsFile);
	string AccountNumber = CurrentClient.AccountNumber;
	ClientsData Client;
	char Answer = 'n';
	cout << endl;
	for (ClientsData& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.AccountBalance = C.AccountBalance - WithdrawBalanceForQuick(AccountNumber, C.AccountBalance);
			break;
		}
	}
	SaveCleintsDataToFile(ClientsFile, vClients);
	return true;
}

bool NormalWithdraw()
{
	NormalWithdrawScreen();
	vector <ClientsData> vClients = LoadClientDataFromFile(ClientsFile);
	string AccountNumber = CurrentClient.AccountNumber;
	ClientsData Client;
	char Answer = 'n';
	cout << endl;
	for (ClientsData& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.AccountBalance = C.AccountBalance - WithdrawBalanceForNormal(AccountNumber, C.AccountBalance);
			break;
		}
	}
	SaveCleintsDataToFile(ClientsFile, vClients);
	return true;
}

bool Deposit()
{
	GeneratScreen("Deposit Screen");
	vector <ClientsData> vClients = LoadClientDataFromFile(ClientsFile);
	string AccountNumber = CurrentClient.AccountNumber;
	ClientsData Client;
	char Answer = 'n';
	cout << endl;
		PrintClientRecord(CurrentClient);

		for (ClientsData& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance = C.AccountBalance + AddForBalance(AccountNumber);
				break;
			}
		}

		
		SaveCleintsDataToFile(ClientsFile, vClients);
		return true;

}

void CheckBalance()
{
	GeneratScreen("Balance");
	for (ClientsData& C : LoadClientDataFromFile(ClientsFile))
	{
		if (C.AccountNumber == CurrentClient.AccountNumber)
		{
			CurrentClient = C;
			break;
		}
	}
	cout << "Your Account Balance is : " << CurrentClient.AccountBalance << endl << endl;
}

void PerformMainMenuOption()
{

	string Option;

	while (true)
	{
		ShowMainMenu();
		std::cout << "Choose what you want to do[1 To 5]? ";
		std::cin >> Option;
		switch (Option[0])
		{
			case '1':
			{
				system("cls");
				QuickWithdraw();
				GoBackToMainMenu();
			}
			break;
			case '2':
			{
				system("cls");
				NormalWithdraw();
				GoBackToMainMenu();
			}
			break;
			case '3':
			{
				system("cls");
				Deposit();
				GoBackToMainMenu();
			}
			break;
			case '4':
			{
				system("cls");
				CheckBalance();
				GoBackToMainMenu();
			}
               break;
			case '5':
			{
				system("cls");
				Login();
			}
                break;
			default:
			{
				std::cout << "Invalid Option, Please Try Again.\n";
				break;
			}
		}
	}

}

void Login()
{ 
	//ClientsData Client;
	GeneratScreen("Login Screen");

	bool loginSuccess = false;

	do
	{
		string AccountNumber, PinCode;
		AccountNumber = ReadAccountNumber();
		PinCode = ReadPinCode();

		if (FindClientByAccountNumberAndPinCode(AccountNumber, PinCode, CurrentClient))
		{
			PerformMainMenuOption();
			loginSuccess = true;
			break;
		}
		else
		{
			cout << "Invalid Account Number or Pin Code.\n";
		}

	} while (!loginSuccess);



}