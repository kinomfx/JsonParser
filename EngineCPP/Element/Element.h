#ifndef ELEMENT_H
#define ELEMENT_H

#include<vector>
#include<string>
#include<iostream>
using namespace std ; 


class Element{
public : 
    virtual string ToString() = 0 ;
    ~Element() = default ;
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
    std::vector<Element*> vec;
    Array(std::vector<Element*>& vec){
        this->vec = vec ; 
    }
    string ToString(){
        string result = "Array : [";
        for(const auto& ele : vec){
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

class JsonElement : public Element {
public : 
    Element* Key  ; 
    Element* Value ; 
    JsonElement(Element* Key , Element* Value){
        this->Key = Key ; 
        this->Value = Value ; 
    }
    string ToString(){
        return Key->ToString() + " : " + Value->ToString() ;
    }
};

class Json : public Element {
public :   
    vector<JsonElement*> elements ;
    Json(vector<JsonElement*> elements){
        this->elements = elements ; 
    }
    string ToString(){
        string result = "Json : {";
        for(auto ele : elements){
            result+= ele->ToString()+",";
        }
        result+= "}";
        return result ;
    }
    void addElement(JsonElement* element){
        elements.push_back(element) ; 
    }
};


#endif