#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

#define clientnamefile "client.text"
enum enMainMenueOptions
{
    eAddNewClient = 1 , ListClient = 2,
    eDeleteClient = 3 , eUpdateClient = 4
    ,eFindClient = 5
};

struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool markFordelet = false;
};

vector <string> SplitTokens(string s1, string Delim)
{
	vector <string> tempVec;
    string word = "";
    size_t po;
    while((po = s1.find(Delim)) != string::npos)
    {
       word = s1.substr(0,po);
       if(Delim != "")
       {
        tempVec.push_back(word);
       } 
		s1.erase(0, po + Delim.length());
    }
    if(s1 != "")
    {
        tempVec.push_back(s1);
    }
    return tempVec;
}

sClient ConvertLineDataToRecord(string Record)
{
    vector <string> VRecord = SplitTokens(Record , "<#//#");
    sClient result ;
    result.AccountNumber = VRecord[0];
    result.PinCode = VRecord[1];
    result.Name = VRecord[2]; 
    result.Phone = VRecord[3];
    result.AccountBalance = stod(VRecord[4]);
    return result;
}

vector <sClient> SaveClientRecordToVector(string filename)
{
    vector <sClient> VSclient;
    fstream Myfile(filename, ios::in);
    if(Myfile.is_open())
    {
        string line;
        sClient client;
        while(getline(Myfile,line))
        {
            client =ConvertLineDataToRecord(line);
            VSclient.push_back(client);
        }
        Myfile.close();
    }
    return VSclient;
}
 
void PrintCurrentLine(sClient  stClient)
{
    cout << "| " << left << setw(15) << stClient.AccountNumber
         << "| " << left << setw(10) << stClient.PinCode
         << "| " << left << setw(40) << stClient.Name
         << "| " << left << setw(12) << stClient.Phone
         << "| " << left << setw(12) << stClient.AccountBalance << "   |" << endl;
}

void PrintAllClients(const vector <sClient>& VClient)
{
    cout<<"\n\t\t\t\tCLIENT LIST ("<<VClient.size()<<") CLIENT (s)\n";
	cout << "_______________________________________________________________________________________________________\n\n";
    cout << "| " << left << setw(15) << "Account Number"
         << "| " << left << setw(10) << "Pin Code"
         << "| " << left << setw(40) << "Client Name"
         << "| " << left << setw(12) << "Phone"
         << "| " << left << setw(12) << "Balance" << "   |" << endl;
    cout << "_______________________________________________________________________________________________________\n\n";
    for(const sClient &S : VClient)
    {
        PrintCurrentLine(S);
    }
    cout << "_______________________________________________________________________________________________________\n\n";
}

string GetAccountNumberFromLine(const string &line, const string &delim = "<#//#")
{
    size_t po = line.find(delim);
    if(po != string::npos)
    {
        return line.substr(0,po);
    }
    return "";
}

bool CheckAccountNumber(const string &namefile ,const string& targetAccountNumber)
{
    fstream Myfile(namefile, ios::in);

    if (Myfile.is_open())
    {
        string line;

        while (getline(Myfile, line))
        {
            if(GetAccountNumberFromLine(line) == targetAccountNumber)
                {    
                    Myfile.close();
                    return true;
                }
        }

        Myfile.close();
    }
    return false;
}

void SaveClientToFile(const string &namefile ,const string &datafile)
{
    fstream Myfile(namefile, ios::out | ios::app);

    if (Myfile.is_open())
    {
        Myfile << datafile << endl;
        Myfile.close();
    }
}

string ClientToLine(sClient client, string delim = "<#//#")
{
    string result = "";

    result += client.AccountNumber + delim;
    result += client.PinCode + delim;
    result += client.Name + delim;
    result += client.Phone + delim;
    result += to_string(client.AccountBalance);

    return result;
}

void AddClientRecord()
{
    sClient client;
    cout<<"----------------------------------------------------------------------------\n";
    cout<<"\t\t\t \033[92m add New client  Screnn \033[0m \n";
    cout<<"----------------------------------------------------------------------------\n";
    cout<<"adding New client :\n";
    cout << "\nEnter account number: ";
    cin >> client.AccountNumber;

    while (CheckAccountNumber(clientnamefile, client.AccountNumber))
    {
        cout << "client with ["<<client.AccountNumber<<"] already exists enter another Account Nmber?\n"; 
        cin >> client.AccountNumber;
    }
    
    cout << "Enter pin code: ";
    cin >> client.PinCode;
    
    cout << "Enter name: ";
    cin.ignore();
    getline(cin, client.Name);
    
    cout << "Enter phone: ";
    getline(cin, client.Phone);
    
    cout << "Enter account balance: ";
    cin >> client.AccountBalance;
    
    SaveClientToFile(clientnamefile, ClientToLine(client));
    cout << "\nClient added successfully!\n";
}
 
void AddNewClient()
{
    char pin = 'n';

    do
    {
        system("cls");

        AddClientRecord();

        cout << "\nDo you want to add more clients? Y/N? ";
        cin >> pin;

    } while (pin == 'y' || pin == 'Y');
}

void ReturnToMainMenu()
{
    cout<<"\nPress any key to go back to Main Menue...";
    system("pause>0");
    system("cls"); 
}

void LoadValidClients(string filename, vector<sClient>& vClient)
{
    fstream Myfile;
    Myfile.open(filename, ios::out);
    if (Myfile.is_open())
    {
        string Dataline;

        for (sClient& C : vClient)
        {
            if (C.markFordelet == false)
            {
                Dataline = ClientToLine(C);
                Myfile << Dataline << endl;
            }
        }

        Myfile.close();
    }
}

bool markfordeleteClientAccountNumber(string AccountNumber, vector <sClient> &vClient)
{
      for(sClient &C : vClient)
    {
        if(C.AccountNumber == AccountNumber)
        {
            C.markFordelet = true;
            return true;
        }
    }
    return false;
}

void cardClient(sClient  stClient)
{
    cout<<"\nThe following are the Client details :\n";
    cout<<"------------------------------------------------------------\n";
    cout<<"Account Number : "<<stClient.AccountNumber<<endl;
    cout<<"Pin Code : "<<stClient.PinCode<<endl;
    cout<<"Client Name : "<<stClient.Name<<endl;
    cout<<"Phone : "<<stClient.Phone<<endl;
    cout<<"Balance : "<<stClient.AccountBalance<<endl;
    cout<<"-------------------------------------------------------------\n";
};

string readclientAccountNumber()
{
    cout<<"\n-------------------------------------------------------------\n";
    cout<<"\t\t\t \033[92mDelete Client Screen \033[0m";
    cout<<"\n-------------------------------------------------------------\n";
    string AccountNumber = "";
    cout<<"please enter Account Number ?";
    cin>>AccountNumber;
    return AccountNumber;
}

bool findClientByAccountNumber(string AccountNumber, vector <sClient> vClient , sClient &Client)
{
    for(sClient C : vClient)
    {
        if(C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

bool deleteClientByAccountNumber(string AccountNumber, vector <sClient> &vClient)
{
    sClient Client;
    char answer = 'N';
    if(findClientByAccountNumber(AccountNumber,vClient,Client))
    {
        cardClient(Client);
        cout<<"\nare you sure you want delete this client? y/n ";
        cin>>answer;
        if (answer == 'y' || answer == 'Y')
        {
            markfordeleteClientAccountNumber(AccountNumber,vClient);
            LoadValidClients(clientnamefile,vClient);
            vClient = SaveClientRecordToVector(clientnamefile);
            cout<<"\n\nclient Deleted successfully.";
            return true;
        }
    }
    else
    {
        cout<<"\nClient with Account Number {"<<AccountNumber<<"} is Not found!";
        return false;
    }
}

string readclientAccountNumber1()
{
    cout<<"\n-------------------------------------------------------------\n";
    cout<<"\t\t\t \033[92m Updata Client info \033[0m ";
    cout<<"\n-------------------------------------------------------------\n";
    string AccountNumber = "";
    cout<<"please enter Account Number ?";
    cin>>AccountNumber;
    return AccountNumber;
}

sClient changeClientRecord(string AccountNumber)
{
    sClient Client;
    
    Client.AccountNumber = AccountNumber;
   
    cout << "Enter pin code: ";
    getline(cin >> ws ,  Client.PinCode);
   
    cout << "Enter name: ";
    getline(cin>>ws , Client.Name);

    cout << "Enter phone: ";
    getline(cin >> ws , Client.Phone);
    
    cout << "Enter account balance: ";
    cin >> Client.AccountBalance;
    return Client;
}

bool UpdataClientByAccountNumber(string AccountNumber, vector <sClient> &vClient)
{
    sClient Client;
    char answer = 'n';
    cout<<"are you sure you want updata this Client y/n";
    cin>>answer;
    if(findClientByAccountNumber(AccountNumber, vClient,Client))
    {
        cardClient(Client);
        if(answer == 'y' || answer == 'Y')
        {
            for(sClient &C : vClient)
            {
                if(C.AccountNumber == AccountNumber)
                {
                    C = changeClientRecord(AccountNumber);
                    break;
                }
            }
        }
        LoadValidClients(clientnamefile, vClient);
        cout<<"\n-------------------------------------------------------------\n";
        cout<<"\n\nclient Deleted successfully.\n";
        return true;
    }
    else
    {
        cout<<"\nClient with Account Number {"<<AccountNumber<<"} is Not found!";
        return false;
    }
}

string readclientAccountNumber2()
{
    cout<<"\n-------------------------------------------------------------\n";
 
    cout<<"\t\t\t \033[92m find Client screen  \033[0m ";
    cout<<"\n-------------------------------------------------------------\n";
    string AccountNumber = "";
    cout<<"please enter Account Number ?";
    cin>>AccountNumber;
    return AccountNumber;
}

bool FindClient(string AccountNumber, vector <sClient> &vClient)
{
    sClient Client;
    if(findClientByAccountNumber(AccountNumber, vClient,Client))
    {
        cardClient(Client);       
        return true;
    }
    else{
        cout<<"\nClient with Account Number {"<<AccountNumber<<"} is Not found!";
        return false;
    }
}

void Theend()
{
    cout<<"-------------------------------------------------------------\n";
    cout << "\t\t\t \033[92m Program Ends :-) \033[0m" << endl;
    cout<<"-------------------------------------------------------------\n";

}

void ShowMainMenu()
{
    cout << "================================================\n";
    cout << "\t\t\033[92mMain Menu Screen\n\033[0m";
    cout << "================================================\n";
    cout << "[1]  Add New Client.\n";
    cout << "[2]  Show Client List.\n";
    cout << "[3]  Delete Client.\n";
    cout << "[4]  Update Client Info.\n";
    cout << "[5]  Find Client.\n";
    cout << "[6]  Exit.\n";
    cout << "================================================\n";
    cout << "Choose what you want to do [1 to 6]: ";
}

void  Menu( )
{
        system("cls");
        int user;
        ShowMainMenu();
        cin>>user;
        switch(user)
        {
            case enMainMenueOptions::eAddNewClient:
            {
                AddNewClient();
                ReturnToMainMenu();
                Menu();
                break;
            }
            case enMainMenueOptions::ListClient:
            {
                system("cls");
                vector <sClient> Client = SaveClientRecordToVector(clientnamefile);
                PrintAllClients(Client);
                ReturnToMainMenu();
                Menu();
                break;
            }
            case enMainMenueOptions::eDeleteClient:
            {
                system("cls");
                vector <sClient> Client = SaveClientRecordToVector(clientnamefile);
                string AccountNumber = readclientAccountNumber();
                deleteClientByAccountNumber(AccountNumber,Client);
                ReturnToMainMenu();
                Menu();
                break;
            }
            case enMainMenueOptions::eUpdateClient:
            {
                system("cls");
                vector <sClient> Client = SaveClientRecordToVector(clientnamefile);
                string AccountNumber = readclientAccountNumber1();
                UpdataClientByAccountNumber(AccountNumber,Client);
                ReturnToMainMenu();
                Menu();
                break;
            }
            case enMainMenueOptions::eFindClient:
            {
                system("cls");
                vector <sClient> Client = SaveClientRecordToVector(clientnamefile);
                string AccountNumber = readclientAccountNumber2();
                FindClient(AccountNumber,Client);
                ReturnToMainMenu();
                Menu();
                break;
            }
                default:
                system("cls");
                Theend();    
                ReturnToMainMenu();
                break;
            }
}
 
int main()
{
    Menu();
    return 0;
}
