#include "Cup.h"
#include <algorithm>
using namespace std;

Cup::Cup(double cup_size){
    this->cup_size=cup_size/1e6;
}

Cup::Cup(){
    cup_size=250/1e6;
}


void Cup::add(Substance substance, double volume_in_ml){
    double sum=0;
    for(int i=0;i<volumes.size();i++){
        sum+=volumes[i]*1e6;
    }
    double available_vol=cup_size*1e6-sum;
    if(available_vol<=0){
        cout<<"Kubek pelen!\n";
    }else{
        double toAdd=std::min(available_vol,volume_in_ml);
        int sub_id=sub_in_cup_id(substance.get_name());
        if(sub_id==-1){
            substances.push_back(substance);
            volumes.push_back(toAdd/1e6);
        }else{
            volumes[sub_id]+=(toAdd/1e6);
        }
        if(available_vol<volume_in_ml)cout<<"W kubku nie ma miejsca, wiec dolano jedynie "<<toAdd<<"ml plynu.\n";
    }
}

void Cup::add(string name, double volume_in_ml){
    int _id=get_substance_id(name);

    if(_id >= 0){
        
        this->add(substancje[_id],volume_in_ml);
    }
}

void Cup::volPerc(string name, double perc){
    if(substances.size()==0)cout<<"Kubek jest pusty! \n";
    int count=substances.size();
    //cout<<substances.size()<<" ile substancji\n";
    double sum=0;
    for(int i=0;i<count;i++){
        sum+=volumes[i]*1e6;
    }
    //cout<<sub_in_cup_id(name)<<" id "<<name<<"\n";
    double temp;
    if(sub_in_cup_id(name)==-1) temp=0;
    else temp=volumes[sub_in_cup_id(name)]*1e6;

    double roznica=(((sum-temp)*perc)/(1.0-perc))-temp;
    //cout<<volumes[get_substance_id(name)]<<" suma\n";
    if(roznica<0)cout<<"Z kubka trzeba cos wyjac a nie dodac!\n";
    else {
        cout<<"Potrzebujesz "<<roznica<<" ml plynu by uzysakc jej "<<perc*100<<"% objetosciowo w kubku!\n";
        add(name,roznica);
    }
    
}

void Cup::masPerc(string name, double perc){
    if(substances.size()==0)cout<<"Kubek jest pusty! \n";
    double sum=0;
    for(int i=0;i<substances.size();i++){
        sum+=substances[i].get_ro()*volumes[i]*1000;
    }
    double temp;
    if(sub_in_cup_id(name)==-1) temp=0;
    else temp=substances[sub_in_cup_id(name)].get_ro()*volumes[sub_in_cup_id(name)]*1000;

    double roznica=(((sum-temp)*perc)/(1.0-perc))-temp;
    //cout<<volumes[get_substance_id(name)]<<" suma\n";
    if(roznica<0)cout<<"Z kubka trzeba cos wyjac a nie dodac!\n";
    else cout<<"Potrzebujesz "<<roznica<<" g plynu by uzysakc jej "<<perc*100<<"% masowo w kubku!\n";
    add(name,(roznica/(substancje[get_substance_id(name)].get_ro()*1000))*1e6);
}

void Cup::przelej(Cup &kubek){
    for(int i=0;i<substances.size();i++){
        kubek.add(substances[i],volumes[i]*1e6);
    }
    substances.clear();
    volumes.clear();
    cout<<"Przelano!\n";
}

int Cup::get_substance_id(string name){
    int count=substancje.size();
    int _id=-1;
    bool run=true;

    while(run){
        _id+=1;
        string sub_name=substancje[_id].get_name();

        if(sub_name == name) run=false;

        if((_id+1==count) && (run==true)){
            cout<<"Nie znaleziono plynu o podanej nazwie: \""<<name<<"\"!\n";
            run=false;
            _id=-1;
        }
    }
    return _id;
}

int Cup::sub_in_cup_id(string name){
    int count=substances.size();
    int _id=-1;
    bool run=true;

    if(count==0) return -1;
    while(run){
        _id+=1;
        string sub_name=substances[_id].get_name();

        if(sub_name == name) run=false;

        if((_id+1>=count) && (run==true)){
            run=false;
            _id=-1;
        }
    }
    return _id;
}

void Cup::volume_percentage(){
    int count=substances.size();
    double sum=0;
    for(int i=0;i<count;i++){
        sum+=volumes[i]*1e6;
    }
    cout<<"Voume coe: ";
    for(int i=0;i<count;i++){
        cout<<volumes[i]*1e6/sum*100<<" - ";
    }
    cout<<"\n";
    
}

void Cup::mass_percentage(){
    int count=substances.size();
    double sum=0;
    for(int i=0;i<count;i++){
        sum+=substances[i].get_ro()*volumes[i]*1000;
    }
    cout<<"Mass coe: ";
    for(int i=0;i<count;i++){
        cout<<substances[i].get_ro()*volumes[i]*1000/sum*100<<" - ";
    }
    cout<<"\n";
}

void Cup::show(){
    cout<<"\n";
    int count=substances.size();
    for(int i=0;i<count;i++){
        double mass=substances[i].get_ro()*volumes[i]*1000;
        cout<<substances[i].get_name()
            <<"; volume: "<<volumes[i]*1e6<<" ml"
            <<"; mass: "<<mass<<" g"<<endl;
    }
    volume_percentage();
    mass_percentage();
    double sum=0;
    for(int i=0;i<volumes.size();i++){
        sum+=volumes[i]*1e6;
    }
    cout<<"Cup volume: "<<cup_size*1e6<<" ml ("<<(sum/(cup_size*1e6))*100<<"%)\n\n";
}