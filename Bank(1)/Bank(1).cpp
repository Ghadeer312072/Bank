#include <iostream>
#include<string>
#include<iomanip>
#include<vector>
#include<fstream>
#include "UserLib.h";
using namespace std;
using namespace UserLib;


enum enOptions {
	Show_Client_List = 1,
	Add_New_Client = 2,
	Delete_Client = 3,
	Update_Client_Info = 4,
	Find_Client = 5,
	Transactions = 6,
	Manage_Users = 7,
	Logout = 8,
};

struct sClient {
	string AccountNumber = "";
	string PinCode = "";
	string Name = "";
	string Phone = "";
	double AccountBalance = 0.0;
	bool MarkAsDelete = false;
};
sUser ActiveUser;
const string ClientsFile = "Clients.txt";

void GoBackToMainMenue();
void GoBackToTransactionsMenue();
bool checkAccessPermisin(enOptions option);
void ShowAccessDeniedScreen();
void Login();


sClient ConvertLineToRecord(string S, string delim = "#//#") {
	vector<string> vClient;
	sClient ClientRecord;
	vClient = spliteString(S, delim);
	ClientRecord.AccountNumber = vClient[0];
	ClientRecord.PinCode = vClient[1];
	ClientRecord.Name = vClient[2];
	ClientRecord.Phone = vClient[3];
	ClientRecord.AccountBalance = stod(vClient[4]);
	return ClientRecord;

}


vector<sClient> LoadCleintsDataFromFile(string FileName) {
	vector<sClient> Clients;
	fstream myfile;
	myfile.open(FileName, ios::in);
	if (myfile.is_open()) {
		string line = "";
		sClient Client;
		while (getline(myfile, line)) {
			Client = ConvertLineToRecord(line);
			if (Client.MarkAsDelete == false)Clients.push_back(Client);
		}
		myfile.close();
	}
	return Clients;

}

void PrintClientRecordLine(sClient C) {
	cout << left << setw(18) << ("| " + C.AccountNumber);
	cout << left << setw(15) << ("| " + C.PinCode);
	cout << left << setw(18) << ("| " + C.Name);
	cout << left << setw(12) << ("| " + C.Phone);
	cout << left << setw(12) << ("| " + to_string(C.AccountBalance));
	cout << endl;

}

void ShowAllClientsScreen() {
	if (!checkAccessPermisin(enOptions::Show_Client_List)) {
		ShowAccessDeniedScreen();
		GoBackToMainMenue();
		return;
	}
	vector <sClient> Clients = LoadCleintsDataFromFile(ClientsFile);

	cout << "Client List (" << Clients.size() << ") Client(s)." << endl;
	cout << "_____________________________________________________________________________________\n\n";

	cout << left << setw(18) << "| Account Number ";
	cout << left << setw(15) << "| Pin Code ";
	cout << left << setw(18) << "| Client Name ";
	cout << left << setw(12) << "| Phone ";
	cout << left << setw(12) << "| Balance " << endl;
	cout << "_____________________________________________________________________________________\n\n";
	if (Clients.size() == 0)
		cout << "\t\tNo Clients Available In the System!\n";
	for (sClient& C : Clients) {
		PrintClientRecordLine(C);
	}
	cout << "_____________________________________________________________________________________\n";

}


void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)\n";
	cout << "-----------------------------------\n";
}


void AddDataLineToFile(string fileName, string DataLine) {

	fstream myfile;
	myfile.open(fileName, ios::out | ios::app);
	if (myfile.is_open()) {
		myfile << DataLine << endl;
		myfile.close();
	}
}


string ConvertRecordToLine(sClient Client, string delim = "#//#") {
	string line = "";
	line += Client.AccountNumber + delim;
	line += Client.PinCode + delim;
	line += Client.Name + delim;
	line += Client.Phone + delim;
	line += to_string(Client.AccountBalance);
	return line;
}


vector<sClient> LoadClientsFromFile(string FileName) {
	vector<sClient> Clients;
	fstream myfile;
	myfile.open(FileName, ios::in);
	if (myfile.is_open()) {
		string line = "";
		sClient Client;
		while (getline(myfile, line)) {
			Client = ConvertLineToRecord(line);
			if (Client.MarkAsDelete == false)Clients.push_back(Client);
		}
		myfile.close();
	}
	return Clients;

}



bool ClientExistsByAccountNumber(string AccountNumber, string FileNmae) {
	fstream myfile;
	sClient Client;
	string line;
	myfile.open(FileNmae, ios::in);
	if (myfile.is_open()) {
		sClient Client;
		string line;
		while (getline(myfile, line)) {
			Client = ConvertLineToRecord(line);
			if (Client.AccountNumber == AccountNumber) {
				myfile.close();
				return true;
			}
		}

		myfile.close();
	}

	return false;

}



sClient ReadNewClient() {
	sClient Client;
	cout << "enter account number? ";
	getline(cin >> ws, Client.AccountNumber);
	while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFile)) {
		cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
	}
	cout << "enter pin code? ";
	getline(cin >> ws, Client.PinCode);
	cout << "enter Name? ";
	getline(cin >> ws, Client.Name);
	cout << "enter Phone? ";
	getline(cin >> ws, Client.Phone);
	cout << "enter account Balance? ";
	cin >> Client.AccountBalance;
	return Client;
}



void AddNewClient() {
	sClient Client;
	Client = ReadNewClient();
	AddDataLineToFile(ClientsFile, ConvertRecordToLine(Client));
}


void AddNewClients() {
	char AddMore = 'Y';
	do {
		cout << "Adding New Client:\n\n";
		AddNewClient();
		cout << "you added successfuly ,do you want to add more?(y/n) \n";
		cin >> AddMore;

	} while (toupper(AddMore) == 'Y');
}


void showAddNewClientsScreen() {
	if (!checkAccessPermisin(enOptions::Add_New_Client)) {
		ShowAccessDeniedScreen();
		GoBackToMainMenue();
		return;
	}
	cout << "\n_____________________________________________\n";
	cout << "\t Add New Clients Screen\n";
	cout << "_____________________________________________\n";
	AddNewClients();

}


string ReadClientAccountNumber()
{
	string AccountNumber = "";

	cout << "\nPlease enter AccountNumber? ";
	cin >> AccountNumber;
	return AccountNumber;

}



vector<sClient> SaveCleintsDataToFile(vector<sClient> Clients, string FileName) {
	fstream myfile;
	string line;
	myfile.open(FileName, ios::out);
	if (myfile.is_open()) {
		for (sClient C : Clients) {
			if (C.MarkAsDelete == false) {
				line = ConvertRecordToLine(C);
				myfile << line << endl;
			}
		}
		myfile.close();
	}
	return Clients;
}



bool FindClientByAccountNumber(vector<sClient> Clients, string AccountNumber, sClient& Client) {
	for (sClient C : Clients) {
		if (C.AccountNumber == AccountNumber) {
			Client = C;
			return true;
		}
	}
	return false;
}



void PrintClient(sClient Client) {
	cout << "The folloing are the client details:\n";
	cout << "---------------------------------------\n";
	cout << left << setw(15) << "Account Number:" << Client.AccountNumber << endl;
	cout << left << setw(15) << "Pin Code:" << Client.PinCode << endl;
	cout << left << setw(15) << "Name:" << Client.Name << endl;
	cout << left << setw(15) << "Phone:" << Client.Phone << endl;
	cout << left << setw(15) << "Account Balance:" << Client.AccountBalance << endl;
	cout << "---------------------------------------\n";

}



bool MarkClientForDeleteByAccountNumber(vector<sClient>& Clients, string AccountNumber) {
	for (sClient& C : Clients) {
		if (C.AccountNumber == AccountNumber) {
			C.MarkAsDelete = true;
			return true;
		}
	}
	return false;
}



bool DeleteClientByAccountNumber(vector<sClient>& Clients, string AccountNumber) {
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(Clients, AccountNumber, Client)) {
		PrintClient(Client);
		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			MarkClientForDeleteByAccountNumber(Clients, AccountNumber);
			SaveCleintsDataToFile(Clients, ClientsFile);
			Clients = LoadCleintsDataFromFile(ClientsFile);

			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}
	else {
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}


}



void ShowDeleteClientScreen() {
	if (!checkAccessPermisin(enOptions::Delete_Client)) {
		ShowAccessDeniedScreen();
		GoBackToMainMenue();
		return;
	}
	cout << "\n_________________________________\n";
	cout << " \tDelete Client Screen\n";
	cout << "_________________________________\n";
	vector<sClient> Clients = LoadCleintsDataFromFile(ClientsFile);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(Clients, AccountNumber);
}




sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}



bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& Clients) {
	sClient Client;
	char doUpdate = 'n';
	if (FindClientByAccountNumber(Clients, AccountNumber, Client)) {
		PrintClient(Client);
		cout << "are you sure you want to update client?(Y/N) \n";
		cin >> doUpdate;
		if (toupper(doUpdate) == 'Y') {
			for (sClient& C : Clients) {
				if (C.AccountNumber == AccountNumber) {
					C = ChangeClientRecord(AccountNumber);
					break;
				}

			}
			SaveCleintsDataToFile(Clients, ClientsFile);

			cout << "\n\nClient Updated Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}



void ShowUpdateClientScreen() {
	if (!checkAccessPermisin(enOptions::Update_Client_Info)) {
		ShowAccessDeniedScreen();
		GoBackToMainMenue();
		return;
	}
	cout << "\n_________________________________\n";
	cout << "\tUpdate Client Screen\n";
	cout << "_________________________________\n";
	vector <sClient> Clients = LoadCleintsDataFromFile(ClientsFile);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, Clients);
}



void ShowFindClientScreen()
{
	if (!checkAccessPermisin(enOptions::Find_Client)) {
		ShowAccessDeniedScreen();
		GoBackToMainMenue();
		return;
	}
	cout << "\n-----------------------------------\n";
	cout << "\tFind Client Screen\n";
	cout << "-----------------------------------\n";

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFile);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();
	if (FindClientByAccountNumber(vClients, AccountNumber, Client))
		PrintClient(Client);
	else
		cout << "\nClient with Account Number [" << AccountNumber << "] is not found!";
}



enum enTransactionOptions {
	Deposit = 1,
	Withdrow = 2,
	Total_Balance = 3,
	Main_Menue = 4,
};



bool DepositAmountFormClient(vector<sClient>& Clients, string AccountNumber, double DepositAmount) {
	char answer;
	cout << "are you sure you want to perform this transaction?(y/n) ";
	cin >> answer;
	if (toupper(answer) == 'Y') {
		for (sClient& C : Clients) {
			if (C.AccountNumber == AccountNumber) {
				C.AccountBalance += DepositAmount;
				cout << "\ndone successfuly, New balnce is " << C.AccountBalance;
				return true;
			}
		}
		return false;
	}


}



double ReadDepositAmount() {
	double amount;
	cout << "Please enter deposit amount?\n";
	cin >> amount;
	return amount;
}



void DepositBanlanceByAccountNumber() {
	string AccountNumber = ReadClientAccountNumber();
	vector<sClient> Clients;
	Clients = LoadCleintsDataFromFile(ClientsFile);
	sClient Client;

	while (!FindClientByAccountNumber(Clients, AccountNumber, Client)) {
		cout << "this Account with " << AccountNumber << " is not found.\n";
		AccountNumber = ReadClientAccountNumber();
	}
	PrintClient(Client);
	double Amount = ReadDepositAmount();
	DepositAmountFormClient(Clients, AccountNumber, Amount);
	SaveCleintsDataToFile(Clients, ClientsFile);
}



void ShowDepositScreen() {
	cout << "___________________________________________\n";
	cout << "\tDeposit Screen\n";
	cout << "___________________________________________\n";

	DepositBanlanceByAccountNumber();
}



short ReadTransactionMenueOption() {
	cout << "\nChoose what do you want to do? [1 to 4]? ";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}



void WithdrowBanlanceByAccountNumber() {
	string AccountNumber = ReadClientAccountNumber();
	vector<sClient> Clients;
	Clients = LoadCleintsDataFromFile(ClientsFile);
	sClient Client;

	while (!FindClientByAccountNumber(Clients, AccountNumber, Client)) {
		cout << "this Account with " << AccountNumber << " is not found.\n";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClient(Client);
	double Amount = ReadDepositAmount();
	while (Amount > Client.AccountBalance) {
		cout << "\n amount exceeds the balance, you can without up to " << Client.AccountBalance << endl;
		Amount = ReadDepositAmount();
	}
	DepositAmountFormClient(Clients, AccountNumber, Amount * -1);
	SaveCleintsDataToFile(Clients, ClientsFile);

}



void ShowWithdrowScreen() {
	cout << "___________________________________________\n";
	cout << "\tWithdrow Screen\n";
	cout << "___________________________________________\n";

	WithdrowBanlanceByAccountNumber();
}




double TotlaBalance() {
	vector<sClient> Clients;
	double Total = 0.0;
	Clients = LoadCleintsDataFromFile(ClientsFile);
	for (sClient& C : Clients) {
		Total += C.AccountBalance;
	}
	return Total;
}



void PrintClientBalance(sClient C) {
	cout << left << setw(18) << ("| " + C.AccountNumber);
	cout << left << setw(18) << ("| " + C.Name);
	cout << left << setw(12) << ("| " + to_string(C.AccountBalance));
	cout << endl;

}



void TotalBalanceScreen() {
	vector<sClient> Clients;
	Clients = LoadCleintsDataFromFile(ClientsFile);
	if (Clients.size() == 0)
		cout << "\t\tNo Clients Available In the System!\n";
	for (sClient& C : Clients) {
		PrintClientBalance(C);
	}
	cout << "_____________________________________________________________________________________\n";

	cout << "Total Balance = " << TotlaBalance();
}



void ShowTotalBalanceScreen() {
	cout << "Total Balance Screen\n";
	cout << "_____________________________________________________________________________________\n";
	cout << left << setw(18) << "| Account Number ";
	cout << left << setw(18) << "| Client Name ";
	cout << left << setw(12) << "| Balance " << endl;
	cout << "_____________________________________________________________________________________\n";

	TotalBalanceScreen();

}



short ReadMainMenueOption() {
	cout << "Choose what do you want to do? [1 to 6]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}



void PerformTransactionsMenueOption(enTransactionOptions Option) {
	switch (Option) {
	case enTransactionOptions::Deposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionsMenue();
		break;
	};
	case enTransactionOptions::Withdrow:
	{
		system("cls");
		ShowWithdrowScreen();
		GoBackToTransactionsMenue();
		break;

	};
	case enTransactionOptions::Total_Balance:
	{
		system("cls");
		ShowTotalBalanceScreen();
		GoBackToTransactionsMenue();
		break;

	};
	case enTransactionOptions::Main_Menue:
	{
		GoBackToMainMenue();
		break;
	}
	}
}



void ShowTransactionsScreen() {
	if (!checkAccessPermisin(enOptions::Transactions)) {
		ShowAccessDeniedScreen();
		GoBackToMainMenue();
		return;
	}
	cout << "________________________________________\n";
	cout << "\tTransactions Screen\n";
	cout << "________________________________________\n";
	cout << "[1] Deposit." << endl;
	cout << "[2] Withdrow." << endl;
	cout << "[3] Total Balance." << endl;
	cout << "[4] Main Menue." << endl;
	PerformTransactionsMenueOption((enTransactionOptions)ReadTransactionMenueOption());
}







void PerfromMainMenueOption(enOptions Option) {
	switch (Option) {
	case enOptions::Show_Client_List:
	{
		system("cls");
		ShowAllClientsScreen();
		GoBackToMainMenue();
		break;
	};
	case enOptions::Add_New_Client:
	{
		system("cls");
		showAddNewClientsScreen();
		GoBackToMainMenue();
		break;
	};
	case enOptions::Delete_Client:
	{
		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenue();
		break;
	};
	case enOptions::Update_Client_Info: {
		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenue();
		break;
	};
	case enOptions::Find_Client:
	{
		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;
	};
	case enOptions::Transactions:
	{
		system("cls");
		ShowTransactionsScreen();
		GoBackToMainMenue();
		break;
	};
	case enOptions::Manage_Users:
	{
		system("cls");
		if (!checkAccessPermisin(enOptions::Manage_Users)) {
			ShowAccessDeniedScreen();
			GoBackToMainMenue();
			break;
		}
		ShowManageUsersScreen();
		GoBackToMainMenue();
		break;
	};
	case enOptions::Logout:
	{
		system("cls");
		Login();
		break;
	};

	}

}

void ShowMainMenue() {
	cout << "========================================\n";
	cout << setw(20) << "Main Menue Screen\n";
	cout << "========================================\n";
	cout << "[1] Show Client List." << endl;
	cout << "[2] Add New Client." << endl;
	cout << "[3] Delete Client" << endl;
	cout << "[4] Update Client Info." << endl;
	cout << "[5] Find Client." << endl;
	cout << "[6] Transactions." << endl;
	cout << "[7] Manage Users." << endl;
	cout << "[8] Logout." << endl;
	cout << "========================================\n";
	PerfromMainMenueOption((enOptions)ReadMainMenueOption());
}




int main() {
	Login();
	system("pause>0");
	return 0;
}

void Login() {
	cout << "=====================================\n";
	cout << setw(20) << "Login Screen\n";
	cout << "=====================================\n\n";

	ActiveUser.UserName = ReadString("Enter UserName? ");
	ActiveUser.Password = ReadString("Enter Password? ");
	while (!FindUser(ActiveUser)) {
		system("cls");
		cout << "Invalid Username/Password!\n";
		ActiveUser.UserName = ReadString("Enter UserName? ");
		ActiveUser.Password = ReadString("Enter Password? ");
	}
	system("cls");
	ShowMainMenue();
}
void GoBackToMainMenue() {
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	system("cls");
	ShowMainMenue();
}

void GoBackToTransactionsMenue() {
	cout << "\n\nPress any key to go back to Transactions Menue...";
	system("pause>0");
	system("cls");
	ShowTransactionsScreen();
}



void ShowAccessDeniedScreen() {
	system("cls");
	cout << "\n________________________________________________________\n";
	cout << "Access Denied,\n";
	cout << "You dont Have Permission To Do this,\n";
	cout << "Please contact your Asmin.\n";
	cout << "\n\n________________________________________________________\n";

}

bool checkAccessPermisin(enOptions option) {
	return ActiveUser.Permissions & 1 << option - 1;
}


