#include<iostream>
#include<vector>
#include<string>
using namespace std;
class observer{
    public:
    virtual void update(string status)=0;
};

class user{
    public:
    string name;
    user(string n):name(n){}
};

class consumer:public user,public observer{
    public:
   consumer(string n):user(n){}
   void update(string status){
    cout<<"consumer"<<name<<"->"<<status
<<endl;
   }
};
class deliveryboy:public user,public observer{
    public:
    deliveryboy(string n):user(n){}
     void update(string status){
        cout<<"deliveryboy"<<name<<"->"<<status<<endl;
     }
};
class paymentstrategy{
    public:
    virtual void pay(int amount)=0;
};
class upi:public paymentstrategy{
    public:
    void pay(int amount){
        cout<<"paid"<<amount<<"via upi\n";
    }
};
class cartitem{
    public:
    string name;
    int price,qty;
    cartitem(string n,int p,int q):name(n),price(p),qty(q){}
};
class cart{
    public:
    vector<cartitem>items;
    void additem(string name,int price,int qty){
        items.push_back(cartitem(name,price,qty));
    }
    int gettotal(){
        int total=0;
        for(auto &i:items){
            total+=i.price*i.qty;}
            return total;
        
    }
};
class order{
    private:
    vector<observer*>observers;
    string status;

    public:
    int totalamount;
    paymentstrategy* payment;
    order(int total):totalamount(total),payment(nullptr){}
    void addobserver(observer* obs){
        observers.push_back(obs);
    }
    void notify(){
        for(auto obs:observers)
        obs->update(status);
    }
    void setstatus(string s){
        status=s;
        notify();
    }
    void setpayment(paymentstrategy* p){
        payment=p;
    }
    void placeorder(){
        cout<<"order placed,amount:"<<totalamount
<<endl;
setstatus("order placed");
if(payment){
    payment->pay(totalamount);
    setstatus("payment done");
}    }

};
class fooddeliverysystem{
    private:
    static fooddeliverysystem* instance;
    fooddeliverysystem(){}
    public:
    static fooddeliverysystem* getinstance(){
        if(instance ==nullptr){
            instance=new fooddeliverysystem();}
            return instance;
        
    }
    vector<user*>users;
    vector<order*>orders;
    void adduser(user* u){
        users.push_back(u);
    }
    void addorder(order* o){
        orders.push_back(o);
    }
};
fooddeliverysystem* fooddeliverysystem::instance=nullptr;
int main(){
    fooddeliverysystem* system=fooddeliverysystem::getinstance();
    consumer* c=new consumer("rahul");
    deliveryboy* d=new deliveryboy("akash");

    system->adduser(c);
    system->adduser(d);

    cart cart;
    cart.additem("pizza",200,2);
    order* o=new order(cart.gettotal());
    o->addobserver(c);
    o->addobserver(d);

    paymentstrategy* p=new upi();
    o->setpayment(p);
    o->placeorder();
    o->setstatus("out for delivery");
    o->setstatus("delivered");
    system->addorder(o);
    return 0;
}