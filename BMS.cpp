#include<iostream>
#include<fstream>
#include<sstream>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;


class Account{
    private:
    string AccountNo,Password;
    int Balance;
    public:
    Account():AccountNo(""), Password(""), Balance(0){}


    void setAccountNo(string id){
        AccountNo = id;
    }
   void setPassword(string pw){
        Password = pw;
    }
    void setBalance(int balance){
        Balance = balance;
    }


    string getAccountNo(){
        return AccountNo;
    }
    string getPassword(){
        return Password;
    }
    int getBalance(){
        return Balance;
    }

};
void openAccount(Account user){
system("cls");
string id, pw;

cout<<"\tEnter Account No: ";
cin>>id;
user.setAccountNo(id);

 cout<<"\tEnter A Strong Password: ";
 cin>>pw;
 user.setPassword(pw);
 
 user.setBalance(0);
 
 ofstream outfile("Account.txt", ios::app);
 if(!outfile){
cout<<"\tError: File Can't Open!"<<endl;
 }
 else{
outfile<<"\t"<<user.getAccountNo()<<" : "<<user.getPassword()<<" : "<<user.getBalance()<<endl<<endl;
cout<<"\tAccount Created Successfuly!"<<endl;
 }
 outfile.close();
Sleep(5000);
}



void addCash(){
system("cls");
string id;
cout<<"\tEnter Account No: ";
cin>>id;

ifstream infile("Account.txt");
ofstream outfile("Account Temp.txt");
if(!infile || !outfile){
cout<<"\tError: File Can't Open!"<<endl;
}

string line;
bool found = false;

while(getline(infile, line)){
stringstream ss;
ss<<line;
string userID, userPW;
int userBalance;
char delimiter;

ss>>userID>>delimiter>>userPW>>delimiter>>userBalance;
if(id == userID){
found = true;
int cash;
cout<<"\tEnter Cash: ";
cin>>cash;

int newBalance = userBalance + cash;
userBalance = newBalance;
outfile<<"\t"<<userID<<" : "<<userPW<<" : "<<userBalance<<endl;
cout<<"\t " <<cash<<" is Credited to your Account & Current Balance Is: "<<userBalance<<endl;
}
else{
outfile<<line<<endl;
}
}
if(!found){
cout<<"\tEnter Valid Account No!"<<endl;
}
outfile.close();
infile.close();
remove("Account.txt");
rename("Account Temp.txt", "Account.txt");
Sleep(5000);
}

void withdraw(){
string id, pw;
cout<<"\tEnter Account No: ";
cin>>id;

cout<<"\tEnter Password: ";
cin>>pw;
ifstream infile("Account.txt");
ofstream outfile("Account Temp.txt");
if(!infile || !outfile){
 cout<<"\tError: File Can't Open!"<<endl;
}

string line;
bool found = false;
while(getline(infile,line)){
stringstream ss;
ss<<line;
string userID, userPW;
int userBalance;
char delimiter;

ss>>userID>>delimiter>>userPW>>delimiter>>userBalance;

if(id==userID && pw == userPW){
found = true;
int cash;
cout<<"\tEnter Cash: ";
cin>>cash;
if(cash <= userBalance){
int newBalance = userBalance - cash;
userBalance = newBalance;
outfile<<"\t"<<userID<<" : "<<userPW<<" : "<<userBalance<<endl;	
cout<<"\tTransaction Was Successful!"<<endl;
cout<<"\tRemaining Balance: "<<userBalance<<endl;
}
else{
cout<<"\tLow Balance!"<<endl;
outfile<<"\t"<<userID<<" : "<<userPW<<" : "<<userBalance<<endl;	
}
}
else{
outfile<<line<<endl;
}
}
if(!found){
cout<<"\tInvalid Account No or Password!"<<endl;
}
outfile.close();
infile.close();
remove("Account.txt");
rename("Account Temp.txt", "Account.txt");
Sleep(5000);
}


void balance(){
system("cls");
string id;
cout<<"\tEnter Account No: ";
cin>>id;

ifstream infile("Account.txt");
if(!infile){
cout<<"\tError: File Can't Open!"<<endl;
}

string line;
bool found = false;

while(getline(infile, line)){
stringstream ss;
ss<<line;
string userID, userPW;
int userBalance;
char delimiter;

ss>>userID>>delimiter>>userPW>>delimiter>>userBalance;
if(id == userID){
found = true;
cout<<"\t Your Balance is : "<<userBalance<<endl;
}
}
if(!found){
cout<<"\tEnter Valid Account No!"<<endl;
}
Sleep(5000);
}



int main(){
    Account user;

    bool exit = false;

    // while loop is used ----> jab tak hum chahe tab tak loop ko chala sake
    while(!exit){
        system("cls");// system clear screen-> is used to hide previous iterations output
        int val;
        cout<<"\tWelcome To Bank Account Management System"<<endl;//\t is used to take gap of tab.
        cout<<"\t*****************************************"<<endl;
        cout<<"\t1.Open New Account."<<endl;
        cout<<"\t2.Add Cash."<<endl;
        cout<<"\t3.Withdraw Cash."<<endl;
        cout<<"\t4.Balance."<<endl;
        cout<<"\t5.Exit."<<endl;
        cout<<"\tEnter Your Choice: ";
        cin>>val;
        if(val==1){
        openAccount(user);
        }

        else if(val==2){
        addCash();	
        }
        else if(val==3){
        withdraw();
        }
        else if(val==4){
        balance();
        }
        else if(val==5){
        system("cls");
        exit = true;
        cout<<"\tGood Luck!"<<endl;
        Sleep(2000);
        }
        Sleep(3000);// 3sec k liye while loop ki output display rahegi
    }
}