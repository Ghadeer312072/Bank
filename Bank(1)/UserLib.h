#pragma once
#include <iostream>
#include<string>
#include<iomanip>
#include<vector>
#include<fstream>
using namespace std;

namespace UserLib {
	const string UsersFile = "Users.txt";

	struct sUser {
		string UserName = "";
		string Password = "";
		int Permissions;
		bool MarkAsDelete = false;
	};

	enum enManageUSersOptions {
		List_Users = 1,
		Add_New_User = 2,
		Delete_User = 3,
		Update_User = 4,
		Find_User = 5,
		Main_Menue_List = 6,
	};

	void ShowManageUsersScreen();
	sUser ConvertUserLineToRecord(string line);
	string ReadString(string message)
	{
		string str = "";

		cout << message;
		getline(cin >> ws, str);

		return str;

	}


	char ReadAnswer(string message) {
		char answer;
		do {
			cout << message;
			cin >> answer;
			answer = tolower(answer);
		} while (answer != 'y' && answer != 'n');
		return answer;
	}

	short ReadMangeUsersMenueOption() {
		short Choice = 0;
		cout << "\nChoose what do you want to do? [1 to 6]? ";
		cin >> Choice;
		while (Choice > 6 || Choice < 1) {
			cout << "invalid option try again!\n";
			cout << "\nChoose what do you want to do? [1 to 6]? ";
			cin >> Choice;
		}
		return Choice;
	}





	vector<sUser> LoadUSersFromFile(string UserFile) {
		vector<sUser> users;
		fstream myfile;
		myfile.open(UserFile, ios::in);
		if (myfile.is_open()) {
			string line = "";
			sUser user;
			while (getline(myfile, line)) {
				user = ConvertUserLineToRecord(line);
				users.push_back(user);
			}

			myfile.close();
		}
		return users;
	}

	void ShowUsersList() {
		vector<sUser> Users;
		Users = LoadUSersFromFile(UsersFile);
		cout << setw(40) << "User List (" << Users.size() << ") User(s)\n";
		cout << "\n________________________________________________________________________________________\n\n";
		cout << left << setw(20) << "|User Name";
		cout << left << setw(20) << "|Password";
		cout << left << setw(20) << "|Permissions" << endl;
		cout << "\n________________________________________________________________________________________\n\n";
		for (sUser& user : Users) {
			cout << left << setw(20) << user.UserName;
			cout << left << setw(20) << user.Password;
			cout << left << setw(20) << user.Permissions << endl;
		}
		cout << "\n________________________________________________________________________________________\n\n";
	}

	vector<string> spliteString(string S, string delim = "#//#") {
		vector<string> vClient;
		short pos = 0;
		string word = "";
		while ((pos = S.find(delim)) != std::string::npos) {
			word = S.substr(0, pos);
			if (word != "") {
				vClient.push_back(word);
			}
			S.erase(0, pos + delim.length());
		}
		if (S != "")vClient.push_back(S);
		return vClient;
	}



	sUser ConvertUserLineToRecord(string line) {
		vector<string> vUser = spliteString(line);
		sUser user;
		user.UserName = vUser[0];
		user.Password = vUser[1];
		user.Permissions = stoi(vUser[2]);
		return user;

	}




	bool FindUser(sUser& user, string FileName = UsersFile) {
		vector<sUser> Users = LoadUSersFromFile(FileName);
		for (sUser& U : Users) {
			if (U.UserName == user.UserName && U.Password == user.Password) {
				user.Permissions = U.Permissions;
				return true;
			}
		}
		return false;
	};
	bool FindUserByUserName(string FileName, sUser& user) {
		vector<sUser> Users = LoadUSersFromFile(FileName);
		for (sUser& U : Users) {
			if (U.UserName == user.UserName) {
				user = U;
				return true;
			}
		}
		return false;
	}


	sUser TryFindUser() {
		sUser user;
		user.UserName = ReadString("Please enter Username? ");

		while (!FindUserByUserName(UsersFile, user)) {
			cout << "the username not found! try again please: \n";
			user.UserName = ReadString("Please enter Username? ");
		}
		return user;

	}

	void ShowFindUserScreen() {
		cout << "____________________________________\n";
		cout << setw(20) << "Find User Screen\n";
		cout << "____________________________________\n\n";
		sUser user = TryFindUser();
		cout << "The following are the client details:\n";
		cout << left << setw(20) << "Username :" << user.UserName << endl;
		cout << left << setw(20) << "Password :" << user.Password << endl;
		cout << left << setw(20) << "Permissions :" << user.Permissions << endl;
		cout << "____________________________________\n\n";
	}


	string convertUserToLine(sUser user, string delim = "#//#") {
		string userLine = "";
		userLine += user.UserName + delim;
		userLine += user.Password + delim;
		userLine += to_string(user.Permissions);
		return userLine;
	}

	void UpdateUserFile(string FileName, sUser user) {
		fstream myfile;
		myfile.open(FileName, ios::out | ios::app);
		if (myfile.is_open()) {
			if (!user.MarkAsDelete) {
				string UserLine = convertUserToLine(user);
				myfile << UserLine << "\n";
			}
			myfile.close();

		}
	}




	int getPermissions() {
		int Permision = 0;
		char answer = 'n';
		answer = ReadAnswer("Do you want to give full access? y/n? ");
		Permision = answer == 'y' ? -1 : 0;
		if (Permision == -1)return Permision;
		cout << "\nDo you want to give access to :\n";
		answer = ReadAnswer("Show Client List? y/n? ");
		Permision |= (answer == 'y' ? 1 << 0 : 0 << 0);

		answer = ReadAnswer("Add New Client? y/n? ");
		Permision |= (answer == 'y' ? 1 << 1 : 0 << 1);

		answer = ReadAnswer("Delete Client? y/n? ");
		Permision |= (answer == 'y' ? 1 << 2 : 0 << 2);

		answer = ReadAnswer("Update Client? y/n? ");
		Permision |= (answer == 'y' ? 1 << 3 : 0 << 3);

		answer = ReadAnswer("Find Client? y/n? ");
		Permision |= (answer == 'y' ? 1 << 4 : 0 << 4);

		answer = ReadAnswer("Transactions? y/n? ");
		Permision |= (answer == 'y' ? 1 << 5 : 0 << 5);

		answer = ReadAnswer("Manage Users? y/n? ");
		Permision |= (answer == 'y' ? 1 << 6 : 0 << 6);

		return Permision;
	}


	void AddNewUser(sUser& user) {
		user.UserName = ReadString("Enter Username? ");
		user.Password = ReadString("Enter Password? ");
		if (!FindUserByUserName(UsersFile, user)) {
			user.Permissions = getPermissions();
			UpdateUserFile(UsersFile, user);
			cout << "you added successfuly.\n";
		}
		else {
			cout << "the user info already exist.\n";
		}
	}

	void AddNewUsers() {
		sUser user;
		char answer = 'y';
		cout << "Adding New User:\n";
		do {
			AddNewUser(user);
			cout << "Do you want to add new one?(y/n)? ";
			cin >> answer;
		} while (answer == 'y' || answer == 'Y');

	}


	void ShowAddNewUserScreen() {
		cout << "____________________________________\n";
		cout << setw(20) << "Add New User Screen\n";
		cout << "____________________________________\n\n";
		AddNewUsers();
	}


	void PrintUserInfo(sUser user) {
		cout << left << setw(20) << "Username: " << user.UserName << endl;
		cout << left << setw(20) << "Password: " << user.Password << endl;
		cout << left << setw(20) << "user permission: " << user.Permissions << endl;
	}



	vector<sUser> MarkeAsDeleted(vector<sUser>& Users, sUser user) {
		for (sUser& U : Users) {
			if (U.UserName == user.UserName && U.Password == user.Password) {
				U.MarkAsDelete = true;
				break;
			}
		}
		return Users;
	}


	void SaveUsersDataToFile(vector<sUser> Users, string FileName) {
		fstream myfile;
		string line;
		myfile.open(FileName, ios::out);
		if (myfile.is_open()) {
			for (sUser& U : Users) {
				if (U.MarkAsDelete == false) {
					line = convertUserToLine(U);
					myfile << line << "\n";
				}
			}
			myfile.close();
		}

	}



	void DeleteUser(vector<sUser> Users, sUser user) {
		char answer = 'n';

		if (FindUser(user)) {
			PrintUserInfo(user);
			cout << "are you sure you want to delete user?(y/n)? ";
			cin >> answer;
			if (answer == 'y' || answer == 'Y') {
				Users = MarkeAsDeleted(Users, user);
				SaveUsersDataToFile(Users, UsersFile);
				cout << "You Deleted successfuly.\n";
			}
		}
		else {
			cout << "the user with these info name: "
				<< user.UserName << " and password: "
				<< user.Password << "is not found!\n";
		}

	}



	void ShowDeleteSecreen() {
		cout << "____________________________________\n";
		cout << setw(20) << "Delete User Screen\n";
		cout << "____________________________________\n\n";
		sUser user;
		user.UserName = ReadString("Enter Username: ");
		user.Password = ReadString("Enter Password: ");
		vector<sUser> Users = LoadUSersFromFile(UsersFile);
		DeleteUser(Users, user);

	}



	sUser ChangeUserInfo(sUser user) {
		user.UserName = ReadString("Enter username: ");
		user.Password = ReadString("Enter Password: ");
		user.Permissions = getPermissions();
		return user;
	}



	void UpdateUser(vector<sUser>& Users, sUser user) {
		char answer = 'n';
		if (FindUser(user)) {
			PrintUserInfo(user);
			cout << "are you sure you want to Update?(y/n)? ";
			cin >> answer;
			if (answer == 'y' || answer == 'Y') {
				for (sUser& U : Users) {
					if (U.UserName == user.UserName && U.Password == user.Password) {
						U = ChangeUserInfo(user);
						SaveUsersDataToFile(Users, UsersFile);
						break;
					}
				}

				cout << "Update successfuly.\n";
			}
		}
		else {
			cout << "the user with these info name: "
				<< user.UserName << " and password: "
				<< user.Password << "is not found!\n";
		}
	}



	void ShowUpdateSecreen() {
		cout << "____________________________________\n";
		cout << setw(20) << "Update User Screen\n";
		cout << "____________________________________\n\n";
		sUser user;
		user.UserName = ReadString("Enter Username: ");
		user.Password = ReadString("Enter Password: ");
		vector<sUser> Users = LoadUSersFromFile(UsersFile);
		UpdateUser(Users, user);

	}

	void GoToManageMenuList() {
		cout << "Press any key to go to manage menu...\n";
		system("pause>0");
		system("cls");
		ShowManageUsersScreen();

	}

	void PerfromMangeUsers(enManageUSersOptions Option) {
		switch (Option) {
		case enManageUSersOptions::List_Users: {
			system("cls");
			ShowUsersList();
			GoToManageMenuList();
			break;
		};
		case enManageUSersOptions::Add_New_User: {
			system("cls");
			ShowAddNewUserScreen();
			GoToManageMenuList();
			break;
		};
		case enManageUSersOptions::Delete_User: {
			system("cls");
			ShowDeleteSecreen();
			GoToManageMenuList();
			break;
		};
		case enManageUSersOptions::Update_User: {
			system("cls");
			ShowUpdateSecreen();
			GoToManageMenuList();
			break;
		};
		case enManageUSersOptions::Find_User: {
			system("cls");
			ShowFindUserScreen();
			GoToManageMenuList();
			break;
		};
		case enManageUSersOptions::Main_Menue_List: {
			break;
		};
		}
	}


	void ShowManageUsersScreen() {

		cout << "\n\n============================================\n";
		cout << setw(20) << "Manage Users Menue Secreen\n";
		cout << "============================================\n";
		cout << "[1] List Users.\n";
		cout << "[2] Add New User.\n";
		cout << "[3] Delete User.\n";
		cout << "[4] Update User.\n";
		cout << "[5] Find User.\n";
		cout << "[6] Main Menue.\n";
		cout << "\n\n============================================\n";
		PerfromMangeUsers((enManageUSersOptions)ReadMangeUsersMenueOption());

	}




}
