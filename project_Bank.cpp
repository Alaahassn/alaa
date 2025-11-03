#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;
string filename = "bank Data.txt";
void show_main_screen();
void return_to_mainScreen();
void show_transactions_menue();
bool search_inFile_withoutPrint(string filename, string acount_num);
/************************************************************* */
void user_managment();
void manage_menue();

string userfile = "Users.txt";
string file_sep = "/#/";
struct sUsers
{
    string name;
    string password;
    string permission;
};
string permissions()
{
    short per;
    char response;
    cout << "\nDo you want to give full access? y/n?  ";
    cin >> response;
    switch (response)
    {
    case ('y'):
        per = -1;
        return to_string(per);
    case ('n'):
        cout << "\nDo you want to give access to:\n";
        cout << "\nShow client List? y/n?  ";
        cin >> response;
        if (response == 'y')
            per = 10;
        /* ************************************************** */
        cout << "\nAdd New Client? y/n?  ";
        cin >> response;
        if (response == 'y')
            per = per & 20;
        /* ************************************************* */
        cout << "\nDelete Client? y/n?  ";
        cin >> response;
        if (response == 'y')
            per = per & 30;
        /* ************************************************* */
        cout << "\nUpdate Client? y/n?  ";
        cin >> response;
        if (response == 'y')
            per = per & 40;
        /* ************************************************* */
        cout << "\nFind Client? y/n?  ";
        cin >> response;
        if (response == 'y')
            per = per & 50;
        /* ************************************************* */
        cout << "\nTransaction? y/n?  ";
        cin >> response;
        if (response == 'y')
            per = per & 60;
        /* ************************************************* */
        cout << "\nManage Users? y/n?  ";
        cin >> response;
        if (response == 'y')
            per = per & 70;
        /* ************************************************* */
    }
    return to_string(per);
}

/************************************* */

string sUser_toOneLine(sUsers user)
{
    string line = user.name + file_sep + (user.password) + file_sep + (user.permission);
    return line;
}
vector<string> split_words(string s, string split = " ")
{
    vector<string> vwords;
    string word = "";
    short pos = s.find(split[0]);
    while (s.find(split[0]) != s.npos)
    {
        word = s.substr(0, pos);
        vwords.push_back(word);
        s = s.erase(0, pos + split.length());
        pos = s.find(split[0]);
    }
    // adding last word
    vwords.push_back(s);

    return vwords;
}

sUsers return_to_suser(string line, string sep = "#")
{
    sUsers user;
    vector<string> vuser;
    vuser = split_words(line, sep);

    user.name = vuser[0];
    user.password = (vuser[1]);
    user.permission = (vuser[2]);

    return user;
}
void print_user_date(sUsers user)
{
    cout << "\nThe following are User Data:";
    cout << "\n----------------------------------------\n";
    cout << "\nUser name:  ";
    cout << user.name;
    cout << "\nPassword:  ";
    cout << user.password;
    cout << "\nPermiision:  ";
    cout << user.permission;
    cout << "\n----------------------------------------\n";
}

vector<sUsers> delete_user_fromVector(vector<sUsers> vusers, sUsers user)
{

    for (int i = 0; i <= vusers.size(); i++)
    {
        if (sUser_toOneLine(vusers[i]) == sUser_toOneLine(user))
        {
            vusers.erase(vusers.begin() + i);
        }
    }
    return vusers;
}

void copy_vector_toFile(string filename, vector<sUsers> vusers)
{
    fstream my_file;
    my_file.open(filename, ios::out); // read mode;
    if (my_file.is_open())
    {
        for (sUsers &user : vusers)
        {
            my_file << sUser_toOneLine(user) << endl;
        }
        my_file.close();
    }
}

vector<sUsers> fill_vector_fromFile(string user_file)
{
    vector<sUsers> vusers;
    sUsers user;
    fstream myFile;
    string line;
    myFile.open(user_file, ios::in);
    if (myFile.is_open())
    {
        while (getline(myFile, line))
        {
            user = return_to_suser(line, file_sep);
            vusers.push_back(user);
        }
    }
    return vusers;
}

/********************************************* */
void returnTo_manage();
void finish_stylingUsers(vector<sUsers> vusers)
{
    cout << "\n                       Users List (" << vusers.size() << ") User(s).\n";
    cout << "___________________________________________________________________________________\n";
    cout << "| " << setw(20) << left << "User Name"
         << "| " << setw(20) << left << "Password"
         << "| " << setw(20) << left << "Permissions" << endl;
    cout << "___________________________________________________________________________________\n";
    for (int i = 0; i < vusers.size(); i++)
    {
        cout << "| " << setw(20) << left << vusers[i].name
             << "| " << setw(20) << left << vusers[i].password
             << "| " << setw(20) << left << vusers[i].permission << endl;
        cout << "\n___________________________________________________________________________________\n";
    }
}
void print_all_users()
{
    vector<sUsers> vusers;
    vusers = fill_vector_fromFile(userfile);
    finish_stylingUsers(vusers);
    returnTo_manage();
}

void add_newUser()
{
    sUsers user;
    char response;
    cout << "\nAdding new User:\n";
    cout << "\nEnter user name? ";
    getline(cin >> ws, user.name);
    cout << "\nEnter password? ";
    cin >> user.password;
    user.permission = permissions();
    // نضيف فى الملف
    string line;
    line = sUser_toOneLine(user);
    fstream user_file;
    user_file.open(userfile, ios::out | ios::app);
    if (user_file.is_open())
    {
        user_file << line << endl;
        user_file.close();
    }

    cout << "\nUser Added Successfully, do you want to add more Users? y/n? ";
    cin >> response;
    if (response == 'y')
        add_newUser();
    else
        returnTo_manage();
}
bool delete_user()
{
    cout << "\nDelete a User\n";
    vector<sUsers> vusers;
    vusers = fill_vector_fromFile(userfile);
    string user_name;
    cout << "Enter user name: ";
    getline(cin >> ws, user_name);
    for (sUsers &user : vusers)
    {
        if (user.name == user_name)
        {
            print_user_date(user);

            bool response = true;
            cout << "\n\nAre you sure to delete this User? press[1] if Yes and [0] if No >>  ";
            cin >> response;
            if (response)
            {
                vusers = delete_user_fromVector(vusers, user);
                copy_vector_toFile(userfile, vusers);
                cout << "\nUser data removed Successfully";
                returnTo_manage();
                return 1;
            }
            else
            {
                cout << "OK, No data is removed!!!";
                returnTo_manage();
                return 1;
            }
        }
    }
    bool res = false;
    cout << "User not found, Are you want to add as a new user? press[1] if Yes and [0] if No >>  ";
    cin >> res;
    if (res)
    {
        add_newUser();
    }
    else
    {
        returnTo_manage();
    }
    return 0;
}
bool find_user(vector<sUsers> vusers, string user_name)
{
    for (sUsers &user : vusers)
    {
        if (user.name == user_name)
            return true;
    }
    return false;
}
void update_user()
{
    cout << "\n                     Update Screen\n";
    string user_name;
    cout << "Enter User name:  ";
    vector<sUsers> vusers = fill_vector_fromFile(userfile);
    getline(cin >> ws, user_name);
    if (find_user(vusers, user_name))
    {
        for (sUsers &user : vusers)
        {
            if (user.name == user_name)
            {
                print_user_date(user);
                bool response = true;
                cout << "\n\nAre you sure to update this User? press[1] if Yes and [0] if No >>  ";
                cin >> response;
                if (response)
                {
                    cout << "\nEnter password: ";
                    cin >> user.password;
                    user.permission = permissions();
                    copy_vector_toFile(userfile, vusers);
                    cout << "\nUser data updated Successfully";
                    returnTo_manage();
                }
                else
                {
                    cout << "\nOK";
                    returnTo_manage();
                }
            }
        }
    }
    else
    {
        bool res = false;
        cout << "User not found, Are you want to add as a new user? press[1] if Yes and [0] if No >>  ";
        cin >> res;
        if (res)
        {
            add_newUser();
        }
        else
        {
            returnTo_manage();
        }
    }
}

bool find_print_user()
{
    cout << "               Find Menue\n";
    vector<sUsers> vusers = fill_vector_fromFile(userfile);
    string user_name;
    cout << "Enter user name: ";
    getline(cin >> ws, user_name);
    if (find_user(vusers, user_name))
    {
        for (sUsers &user : vusers)
        {
            if (user.name == user_name)
            {
                print_user_date(user);
                returnTo_manage();
                return 1;
            }
        }
    }
    else
    {
        bool res = false;
        cout << "User not found, Are you want to add as a new user? press[1] if Yes and [0] if No >>  ";
        cin >> res;
        if (res)
        {
            add_newUser();
        }
        else
        {
            returnTo_manage();
        }
    }
    return 1;
}

void manage_menue()
{
    system("cls");
    cout << "\n=============================================\n";
    cout << "             Manage Users Main Menue               ";
    cout << "\n=============================================\n";
    cout << "\n[1] List Users.";
    cout << "\n[2] Add New Users.";
    cout << "\n[3] Delete Users.";
    cout << "\n[4] Update Users.";
    cout << "\n[5] Find Users.";
    cout << "\n[6] Main Menue.";
    cout << "\n=============================================\n";
}

void user_managment()
{
    manage_menue();
    short res;
    cout << "\nChoose what do you want to do?  [1 to 6]? ";
    cin >> res;
    switch (res)
    {
    case (1):
        print_all_users();
        break;

    case (2):
        add_newUser();
        break;

    case (3):
        delete_user();
        break;

    case (4):
        update_user();
        break;

    case (5):
        find_print_user();
        break;

    case (6):
            show_main_screen();
        break;
    }
}

void returnTo_manage()
{
    cout << "Press any key to return to transaction menue";
    system("pause>0");
    user_managment();
}

// vector<string> split_words(string s, char split = ' ')
// {
//     vector<string> vwords;
//     string word = "";
//     for (int i = 0; i < s.length(); i++)
//     {
//         if (i + 1 == s.length())
//         {
//             word += s[i];
//             vwords.push_back(word);
//         }
//         if (s[i] == split)
//         {
//             vwords.push_back(word);
//             word = "";
//         }
//         else
//         {
//             word += s[i];
//         }
//     }
//     return vwords;
// }

struct record
{
    string acount_num;
    string pinCode;
    string name;
    string phone;
    double acount_balance;
};

record return_to_record(string line, string sep = "#")
{
    record data;
    vector<string> vdata;
    vdata = split_words(line,sep);

    data.acount_num = vdata[0];
    data.pinCode = vdata[1];
    data.name = vdata[2];
    data.phone = vdata[3];
    data.acount_balance = stod(vdata[4]); // cast string to double

    return data;
}

void finish_and_style(vector<record> vclients)
{
    system("cls");
    cout << "                             Client List (" << vclients.size() << ") Clients.               \n";
    cout << "_________________________________________________________________________________________________\n\n";
    cout << "| Account Number | Pin Code   | Client Name                       | Phone           | Balance    \n";
    cout << "_________________________________________________________________________________________________\n";
    for (record &data : vclients)
    {
        cout << "| " << setw(14) << left << data.acount_num
             << " | " << setw(10) << left << data.pinCode
             << " | " << setw(33) << left << data.name
             << " | " << setw(15) << left << data.phone
             << " | " << setw(10) << left << data.acount_balance;
        cout << endl;
    }
}

void print_All_clients(string file_name)
{
    fstream my_file;
    string line;
    record data;
    vector<record> vclient;
    my_file.open(file_name, ios::in);
    if (my_file.is_open())
    {
        while (getline(my_file, line))
        {
            data = return_to_record(line);
            vclient.push_back(data);
        }
        my_file.close();
    }
    finish_and_style(vclient);
}

void fill_clientData(record &data)
{
    cout << "Please Enter Client Data:\n\n";
    cout << "Enter Account number:  ";
    getline(cin >> ws, data.acount_num);
    while(search_inFile_withoutPrint(filename, data.acount_num))
    {
        cout << "Client with Account number (" << data.acount_num << ") is already present, Please Enter a new Account number >>  ";
        getline(cin >> ws, data.acount_num);
    }
        cout << "Enter PinCode:  ";
        getline(cin, data.pinCode);
        cout << "Enter name:  ";
        getline(cin, data.name);
        cout << "Enter Phone:  ";
        getline(cin, data.phone);
        cout << "Enter Account Balance:  ";
        cin >> data.acount_balance;
    }

string record_to_oneLine(record data)
{
    string line = data.acount_num + "#" + data.pinCode + "#" + data.name + "#" + data.phone + "#" + to_string(data.acount_balance);
    return line;
}

void Add_new_clients()
{
    char more = 'Y';
    record data;
    string line;
    fstream bank_file;
    do
    {
        fill_clientData(data);
            line = record_to_oneLine(data);
            bank_file.open(filename, ios::out | ios::app);
            if (bank_file.is_open())
            {
                bank_file << line << endl;
                bank_file.close();
            }
            cout << "Client added successfully, Do you want to add more clients Yes or No >>  ";
            cin >> more;
            cout << endl;
    } while (more == 'Y' || more == 'y');
}

vector<record> fillRecord_fromFile(string file_name)
{
    fstream my_file;
    string line;
    record data;
    vector<record> vclient;
    my_file.open(file_name, ios::in);
    if (my_file.is_open())
    {
        while (getline(my_file, line))
        {
            data = return_to_record(line);
            vclient.push_back(data);
        }
        my_file.close();
    }
    return vclient;
}

bool search_inFile_withoutPrint(string filename, string acount_num)
{
    vector<record> vclients = fillRecord_fromFile(filename);
    for (record &data : vclients)
    {
        if (data.acount_num == acount_num)
        {
            return 1;
        }
    }
    return 0;
}

void print_record_of_clients(record data)
{
    cout << "\nThe following are Client Data:";
    cout << "\n----------------------------------------\n";
    cout << "\nAccount number:  ";
    cout << data.acount_num;
    cout << "\nPinCode:  ";
    cout << data.pinCode;
    cout << "\nname:  ";
    cout << data.name;
    cout << "\nPhone:  ";
    cout << data.phone;
    cout << "\nAccount Balance:  ";
    cout << data.acount_balance;
    cout << "\n----------------------------------------\n";
}

vector<record> delete_record(vector<record> vclients, record data)
{

    for (int i = 0; i <= vclients.size(); i++)
    {
        if (record_to_oneLine(vclients[i]) == record_to_oneLine(data))
        {
            vclients.erase(vclients.begin() + i);
        }
    }
    return vclients;
}

void copy_vector_toFile(string filename, vector<record> vclients)
{
    fstream my_file;
    my_file.open(filename, ios::out); // read mode;
    if (my_file.is_open())
    {
        for (record &data : vclients)
        {
            my_file << record_to_oneLine(data) << endl;
        }
        my_file.close();
    }
}

bool delete_client_fromFile(string filename, string acount_num)
{
    vector<record> vclients = fillRecord_fromFile(filename);
    for (record &data : vclients)
    {
        if (data.acount_num == acount_num)
        {
            print_record_of_clients(data);

            bool response = true;
            cout << "\n\nAre you sure to delete this client? press[1] if Yes and [0] if No >>  ";
            cin >> response;
            if (response)
            {
                vclients = delete_record(vclients, data);
                copy_vector_toFile(filename, vclients);
                cout << "\nClient data removed Successfully";
            }
            else
            {
                cout << "OK, No data is removed!!!";
            }

            return 1;
        }
    }
    cout << "Client with Account number (" << acount_num << ") Not Found!";
    return 0;
}

vector<record> update_record(vector<record> &vclients, record data)
{
    for (record &line : vclients)
    {
        if (line.acount_num == data.acount_num)
        {
            cout << "Enter PinCode:  ";
            getline(cin >> ws, line.pinCode);
            cout << "Enter name:  ";
            getline(cin, line.name);
            cout << "Enter Phone:  ";
            getline(cin, line.phone);
            cout << "Enter Account Balance:  ";
            cin >> line.acount_balance;
        }
    }
    return vclients;
}

bool update_clientData(string filename, string acount_num)
{
    vector<record> vclients = fillRecord_fromFile(filename);
    for (record &data : vclients)
    {
        if (data.acount_num == acount_num)
        {
            print_record_of_clients(data);

            bool response = true;
            cout << "\n\nAre you sure to Updata this client data? press[1] if Yes and [0] if No >>  ";
            cin >> response;
            if (response)
            {
                vclients = update_record(vclients, data);
                copy_vector_toFile(filename, vclients);
                cout << "\nClient data Updated Successfully";
            }
            else
            {
                cout << "OK, No data is Updated!";
            }

            return 1;
        }
    }
    cout << "Client with Account number (" << acount_num << ") Not Found!";
    return 0;
}

bool search_inFile(string filename, string acount_num)
{
    vector<record> vclients = fillRecord_fromFile(filename);
    for (record &data : vclients)
    {
        if (data.acount_num == acount_num)
        {
            print_record_of_clients(data);

            return 1;
        }
    }
    cout << "Client with Account number (" << acount_num << ") Not Found!";
    return 0;
}

void return_to_mainScreen()
{
    cout << "\nPress any Key to go back to Main Menue ........";
    system("pause>0");
    show_main_screen();
}

vector<record> load_All_clients(string file_name)
{
    fstream my_file;
    string line;
    record data;
    vector<record> vclient;
    my_file.open(file_name, ios::in);
    if (my_file.is_open())
    {
        while (getline(my_file, line))
        {
            data = return_to_record(line);
            vclient.push_back(data);
        }
        my_file.close();
    }
    return vclient;
}

void withdraw_from_record(record &data)
{
    bool sure = true;
    double amount = 0;
    cout << "Please enter withdraw amount? ";
    cin >> amount;
    while (amount > data.acount_balance)
    {
        cout << "\nSorry, the amount Exceeds the balance, the client balance is " << data.acount_balance;
        cout << "\nPlease enter another amount? ";
        cin >> amount;
    }
    cout << "\n\nAre you sure to  perford this Transaction? press[1] if Yes and [0] if No >>  ";
    cin >> sure;
    if (sure)
    {
        data.acount_balance -= amount;
        cout << "\nDone Successfully, New balance is : " << data.acount_balance;
    }
    else
    {
        cout << "OK, No any action";
    }
    }
void deposit_to_record(record& data)
{   
    bool sure = true;
    double amount = 0;
    cout << "Please enter deposit amount? ";
    cin >> amount;
    cout << "\n\nAre you sure to  perford this Transaction? press[1] if Yes and [0] if No >>  ";
    cin >> sure;
    if (sure)
    {
        data.acount_balance += amount;
        cout << "\nDone Successfully, New balance is : " << data.acount_balance;
    }
    else
    {
        cout << "OK, No any action";
    }
    }
bool deposit()
{
    string acount_num;
    bool sure = true;
    cout << "please enter Account number? ";
    cin >> acount_num;
    vector<record> vclients = fillRecord_fromFile(filename);
    for (record &data : vclients)
    {
        if (data.acount_num == acount_num)
        {
            print_record_of_clients(data);
                deposit_to_record(data);
                copy_vector_toFile(filename, vclients);
            
            return 1;
        }
    }
    cout << "Client with Account number (" << acount_num << ") Not Found!";
    return 0;
}
bool withdraw()
{
    string acount_num;
    bool sure = true;
    cout << "please enter Account number? ";
    cin >> acount_num;
    vector<record> vclients = fillRecord_fromFile(filename);
    for (record &data : vclients)
    {
        if (data.acount_num == acount_num)
        {
            print_record_of_clients(data);
            cout << "\n\nAre you sure to  perford this Transaction? press[1] if Yes and [0] if No >>  ";
            cin >> sure;
            if (sure)
            {
                withdraw_from_record(data);
                copy_vector_toFile(filename, vclients);
            }
            else
            {
                cout << "OK, No any action";
            }
            return 1;
        }
    }
    cout << "Client with Account number (" << acount_num << ") Not Found!";
    return 0;
}
void show_balance_list()
{
    vector<record> vclients = load_All_clients(filename);
    double total_balance = 0;
    system("cls");
    cout << "                             Balance List (" << vclients.size() << ") Clients.               \n";
    cout << "_________________________________________________________________________________________________\n\n";
    cout << "| Account Number | Client Name                       | Balance    \n";
    cout << "_________________________________________________________________________________________________\n";
    for (record &data : vclients)
    {
        cout << "| " << setw(14) << left << data.acount_num
             << " | " << setw(33) << left << data.name
             << " | " << setw(10) << left << data.acount_balance;
        total_balance += data.acount_balance;
        cout << endl;
    }
    cout << "_________________________________________________________________________________________________\n";
    cout << setw(60) << left << "Total balance = " << total_balance << endl;
}
void return_to_transaction_Screen()
{
    cout << "\nPress any Key to go back to Transaction Menue ........";
    system("pause>0");
    show_transactions_menue();
}

void Transaction()
{
    int choice = 1;
    cout << "Choose what to do you want to do? [1 to 4]?  ";
    cin >> choice;
    switch (choice)
    {
    case (1):
        system("cls");
        cout << "\n-----------------------------------------\n";
        cout << "\n             Deposit Screen               \n";
        cout << "\n-----------------------------------------\n";
        deposit();
        return_to_transaction_Screen();
        break;

    case (2):
        system("cls");
        cout << "\n-----------------------------------------\n";
        cout << "\n             withdraw Screen               \n";
        cout << "\n-----------------------------------------\n";
        withdraw();
        return_to_transaction_Screen();
        break;

    case (3):
        system("cls");
        show_balance_list();
        return_to_transaction_Screen();
        break;

    case (4):
        show_main_screen();
        break;

    default:
        system("cls");
        cout << "\nNot correct, Your choice is not in range";
        return_to_transaction_Screen();
    }
}

void show_transactions_menue()
{
    system("cls");
    cout << "=======================================================\n";
    cout << setw(15) << left << "Transactions Menue Screen\n";
    cout << "=======================================================\n";
    cout << setw(10) << left << "[1] Deposit.\n";
    cout << setw(10) << left << "[2] Withdraw.\n";
    cout << setw(10) << left << "[3] Total balance.\n";
    cout << setw(10) << left << "[4] Main Menue.\n";
    cout << "=======================================================\n";
    Transaction();
}

void bank_project(string filename)
{
    int choice = 1;
    string acount_num;
    cout << "Choose what do you want to do? [1 to 8]? >>  ";
    cin >> choice;
    switch (choice)
    {
    case (1):
        print_All_clients(filename);
        return_to_mainScreen();
        break;

    case (2):
        system("cls");
        cout << "\n-----------------------------------------\n";
        cout << "\n             Add New Client               \n";
        cout << "\n-----------------------------------------\n";
        Add_new_clients();
        return_to_mainScreen();
        break;

    case (3):
        system("cls");
        cout << "\n-----------------------------------------\n";
        cout << "\n           Delete Client Screen               \n";
        cout << "\n-----------------------------------------\n";
        cout << "Please  Enter the Account number >>  ";
        cin >> acount_num;
        delete_client_fromFile(filename, acount_num);
        return_to_mainScreen();
        break;

    case (4):
        system("cls");
        cout << "\n-----------------------------------------\n";
        cout << "\n           Update Client Screen               \n";
        cout << "\n-----------------------------------------\n";

        cout << "Please  Enter the Account number >>  ";
        cin >> acount_num;
        update_clientData(filename, acount_num);
        return_to_mainScreen();
        break;

    case (5):
        system("cls");
        cout << "\n-----------------------------------------\n";
        cout << "\n           Find Client Screen               \n";
        cout << "\n-----------------------------------------\n";

        cout << "Please  Enter the Account number >>  ";
        cin >> acount_num;
        search_inFile(filename, acount_num);
        return_to_mainScreen();
        break;

    case(6):
        show_transactions_menue();
        break;

    case(7):
        user_managment();
        break;

    case (8):
        system("cls");
        cout << "\n-----------------------------------------\n";
        cout << "\n           Login Screen             \n";
        cout << "\n-----------------------------------------\n";
        cout << "Enter Username?  ";
        break;

    default:
        system("cls");
        cout << "\nNot correct, Your choice is not in range";
        return_to_mainScreen();
    }
}

void show_main_screen()
{
    system("cls");
    cout << "=======================================================\n";
    cout << setw(15) << left << "Main Menue Screen\n";
    cout << "=======================================================\n";
    cout << setw(10) << left << "[1] Show Clients List.\n";
    cout << setw(10) << left << "[2] Add New Client.\n";
    cout << setw(10) << left << "[3] Delete Client.\n";
    cout << setw(10) << left << "[4] Update Client Info.\n";
    cout << setw(10) << left << "[5] Find Client.\n";
    cout << setw(10) << left << "[6] Transactions.\n";
    cout << setw(10) << left << "[7] Manage Users.\n";
    cout << setw(10) << left << "[8] Logout.\n";
    cout << "=======================================================\n";
    bank_project("bank Data.txt");
}

int main()
{
    show_main_screen();
    system("pause>0");
    return 0;
}