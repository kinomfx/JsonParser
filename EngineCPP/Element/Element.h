#ifndef ELEMENT_H
#define ELEMENT_H

#include<vector>
#include<string>
#include<iostream>
using namespace std ; 


class Element{
public : 
    string virtual ToString() = 0 ;
};
class Boolean : public Element{
public : 
    bool flag;
    Boolean(bool flag){
        this->flag = flag; 
    }
    string ToString(){
        if(flag) return "True";
        else return "False";
    }
};

class Array : public Element{
public : 
    vector<Element*> vec ; 
    Array(vector<Element*>& vec){
        this->vec = vec ; 
    }
    string ToString(){
        string result = "Array : [";
        for(auto ele : vec){
            result+= ele->ToString()+",";
        }
        result+= "]";
        return result ; 
    }
};

class Integer : public Element{
public : 
    int integer ; 
    Integer(int integer){
        this->integer = integer;
    }
    string ToString(){
        return to_string(integer);
    }
};

class String : public Element {
public : 
    string str ; 
    String(string str){
        this->str = str ; 
    }
    string ToString(){
        return str ; 
    }
};

#endif