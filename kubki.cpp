#include <iostream>
#include <vector>
#include "Substance.h"
#include "Cup.h"
using namespace std;


int main(){
    Cup kubek1(1200.0);
    kubek1.add(substancje[1],100);
    kubek1.add(substancje[0],50);
    kubek1.add("woda",50);
    //kubek1.add("kwas",100);
    kubek1.add("woda",100);
    //cout<<"Kubek1: \n";
    kubek1.volPerc("oliwa", 0.7);
    kubek1.show();
    
    kubek1.masPerc("krew",0.3);
    kubek1.show();
    
    Cup kubek2;
    kubek2.add("mleko",50);
    kubek1.przelej(kubek2);
    cout<<"Kubek1: \n";
    kubek1.show();
    cout<<"Kubek2: \n";
    kubek2.show();
    //kubek1.show();*/
    return 0;
}