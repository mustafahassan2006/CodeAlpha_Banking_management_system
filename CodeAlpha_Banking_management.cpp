#include<iostream>
#include<string>
#include<fstream>
#include<ctime>
#include <cstdlib>
using namespace std;
void Menu();
class Account;
string GetValidChoice();
int GetValidAcc(int totalAccounts, Account *accounts[]);
string Returntime();
void CreateAccount(Account *accounts[],bool &AccountCreated,int &TotalAccounts);
class Transaction;
class Customer{
    protected:
    string Name,address;
    int age;
    public:
    Customer(){
        Name="Null";
        address="Null";
        age=0;
    }
    Customer(string name, string Address, int Age){
        Name=name;
        address=Address;
        age=Age;
    }
    string GetName(){
        return Name;
    }
    string GetAdress(){
        return address;
    }
    int GetAge(){
        return age;
    }
    void SetName(string name){
        Name=name;
    }
    void setAdress(string Address){
         address=Address;
    }
    void setAge(int Age){
         age=Age;
    }
    friend Account;
};
class Account:public Customer{
    protected:
    int withdrawals;
    string AccountNumber;
    float Balance;
    public:
    Account():Customer(){
        withdrawals=0;
    }
    Account(string Acc, string name, string Adress, int age):Customer(name,Adress,age){
        AccountNumber=Acc;
        Name=name;
        Balance=0;
        withdrawals=0;
    }
    void displayinfo(){
        cout<<"\n\n******Account Info******"<<endl;
        cout<<"Name: "<<Name<<endl;
        cout<<"Account Number: "<<AccountNumber<<endl;
        cout<<"Balance: "<<Balance<<endl;
        cout<<"Withdrawals this month: "<<withdrawals<<endl;
        cout<<"*************************\n"<<endl;
        cout<<"\n\n\n";
     }
     ~Account(){}
    Account& operator +(float amount){
        Balance+=amount;
        return *this;
    }
    Account& operator -(float amount){
        Balance-=amount;
        return *this;
    }
    string getAcc(){
        return AccountNumber;
    }
    friend Transaction;
};
class Transaction{
    float Amount;
    public:
    void withdrawal(Account* ACC){
        cout<<"Enter Amount to withdrawal from your Account\n Name: "<<ACC->Name<<" \nAcc Number: "<<ACC->AccountNumber<<"\n $: ";
        cin>>Amount;
        if(ACC->Balance-Amount<0){
            cout<<"Sorry cannot withdrawal insufficient balance "<<endl;
        }
        else{
            cout<<"\n\n***************************************\n"<<endl;
            cout<<"Amount "<<Amount<<" Withdrawn Successfully "<<endl;
            cout<<"Old Balance: "<<ACC->Balance<<endl;
            ACC->Balance-=Amount;
            cout<<"New Balance: "<<ACC->Balance<<endl;
            ACC->withdrawals++;
            cout<<"***************************************\n"<<endl;
            fstream out(ACC->AccountNumber+"_history.txt",ios::app|ios::binary);
            out<<"$"<<Amount<<" Withdrawn successfully at \t"<<Returntime();
            out.close();
        }

    }
    void deposit(Account* ACC){
        cout<<"Enter Amount to deposit in your Account\n Name: "<<ACC->Name<<"\n Acc Number: "<<ACC->AccountNumber<<"\n $: ";
        cin>>Amount;
        cout<<"\n\n***************************************\n"<<endl;
        cout<<"Amount "<<Amount<<" Deposited Successfully "<<endl;
        cout<<"Old Balance: "<<ACC->Balance<<endl;
        ACC->Balance+=Amount;
        cout<<"New Balance: "<<ACC->Balance<<endl;
        cout<<"***************************************\n"<<endl;
        fstream out(ACC->AccountNumber+"_history.txt",ios::app|ios::binary);
        out<<"$"<<Amount<<" Deposited successfully at \t"<<Returntime();
        out.close();
    }
    void TransferFunds(Account* from, Account* To){
    do
    {
        cout<<"Please enter the amount to send $: ";
        cin>>Amount;
    } while (!Amount>0);
    if(from->Balance-Amount>=0){
        *from-Amount;
        *To+Amount;
        cout<<"\n\n*****Funds transferred successfully*****"<<endl;
        cout<<"From: "<<from->AccountNumber<<" Titled: "<<from->Name<<endl;
        cout<<"Remaining Balance $"<<from->Balance<<endl;
        cout<<"To: "<<To->AccountNumber<<" Titled: "<<To->Name<<endl;
        cout<<"New Balance $"<<To->Balance<<endl;
        cout<<"***************************************\n"<<endl;
        fstream out(from->AccountNumber+"_history.txt",ios::app|ios::binary);
        out<<"$"<<Amount<<" sent to Account Number "<<To->AccountNumber<<" Titled "<<To->Name<< " at \t"<<Returntime();
        out.close();
        fstream out2(To->AccountNumber+"_history.txt",ios::app|ios::binary);
        out2<<"$"<<Amount<<" Received from Account Number "<<from->AccountNumber<<" Titled "<<from->Name<< " at \t"<<Returntime();
        out2.close();
    }
    else{
        cout<<"Cannot transfer!!! Insufficient Balance"<<endl;
    }
    }

};
int main(){
    int size;
    int TotalAccounts = 0;
    bool AccountCreated=false;
    Transaction transections;
    cout<<"Enter Numbers of people you want program for ";
    cin>>size;
    Account *accounts[size];
    string choice;
    do{
        Menu();
        choice=GetValidChoice();
        if (choice == "1"){                // creating account
            CreateAccount(accounts,AccountCreated,TotalAccounts);
        }
        else if(choice=="2"){ // transfer
            if(AccountCreated){
                int AccSend, AccRec;
                cout<<"Please Enter Sender Info "<<endl;
                AccSend=GetValidAcc(TotalAccounts,accounts);
                cout<<"Please Enter Receiver Info "<<endl;
                AccRec=GetValidAcc(TotalAccounts,accounts);
                if(AccRec==AccSend){
                    cout<<"Sender and Receiver account can not be same "<<endl;
                }
                else{
                    transections.TransferFunds(accounts[AccSend],accounts[AccRec]);
                }
            }
            else{
                cout<<"Cannot transfer no accounts created "<<endl;
            }
        }
        else if(choice=="3"){        //withdrawal money
            if(AccountCreated){
                transections.withdrawal(accounts[GetValidAcc(TotalAccounts, accounts)]);;
            }
            else{
                cout<<"Cannot perform function as no account created "<<endl;
            }
        }
        else if(choice=="4"){    // deposit money
            if(AccountCreated){
                transections.deposit(accounts[GetValidAcc(TotalAccounts, accounts)]);
            }
            else{
                cout<<"Cannot perform this function as No account created"<<endl;
            }
        }
        else if(choice=="5"){  //print acc details
            if(AccountCreated){
                accounts[GetValidAcc(TotalAccounts, accounts)]->displayinfo();
            }
            else{
                cout<<"No account created ";
            }
            }
        else if(choice=="0"){           // exit
                cout<<"Exiting program....."<<endl;
                break;
        }
        else if(choice=="6"){
            if(AccountCreated){
                string filename=accounts[GetValidAcc(TotalAccounts, accounts)]->getAcc()+"_history.txt";
                system(("notepad.exe "+filename).c_str());
            }
            else{
                cout<<"No account created ";
            }
        }
    }while(TotalAccounts<=size);
    for (int i = 0; i < TotalAccounts; i++) {
        delete accounts[i];
    }
    cout<<"Program ended......"<<endl;
    return 0;

}
void Menu(){
    cout<<"Enter 1 to make a new account "<<endl;
    cout<<"Enter 2 to for transferring money "<<endl;
    cout<<"Enter 3 to make a withdrawal "<<endl;
    cout<<"Enter 4 to make a deposit "<<endl;
    cout<<"Enter 5 to get account details "<<endl;
    cout<<"Enter 6 to get account History  "<<endl;
    cout<<"Enter 0 to exit "<<endl;
}
void CreateAccount(Account *accounts[],bool &AccountCreated,int &TotalAccounts){
    string tempName,adress;
    int age;
    cout<<"Enter your Age ";
    cin>>age;
    cin.ignore();
    if(age>=18){
        cout<<"Enter Name ";
        getline(cin,tempName);
        cout<<"Enter Your Adress ";
        getline(cin,adress);
        accounts[TotalAccounts]=new Account(to_string((TotalAccounts+10000)),tempName,adress,age);
        cout<<" Account successfully created your info: "<<endl;
        accounts[TotalAccounts]->displayinfo();
        ofstream out(to_string((TotalAccounts+10000))+"_history.txt",ios::app|ios::binary);
        out<<"Account created\t"+Returntime();
        out.close();
        TotalAccounts++;
        AccountCreated=true;
    }
    else{
        cout<<"Sorry you can't make a account ";
    }
}   
string Returntime(){
    time_t now = time(0);               
    char* dt = ctime(&now);
    return string(dt);
}
int GetValidAcc(int totalAccounts, Account *accounts[]){
    bool accExist=false;
    string Acc;
    do
    {
        cout<<"Enter Account Number: ";
        cin>>Acc;
        for (int i = 0; i < totalAccounts; i++){
            if(accounts[i]->getAcc()==Acc){
                accExist=true;
                return i;
            }
        }
        if(!accExist){
            cout<<"No such account exists "<<endl;
            }
    }while (!accExist);
    return 0;
}
string GetValidChoice(){
    bool valid=true;
    string choice;
    do
    {
        if(!valid){
            cout<<"Sorry you have entered invalid choice "<<endl;
        }
        cout<<"Enter Your Choice: (input 0-6) ";
        cin>>choice;
        valid=false;
    } while (!(choice=="0"||choice=="1"||choice=="2"||choice=="3"||choice=="4"||choice=="5"||choice=="6"));
    return choice;
}