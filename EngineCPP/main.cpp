#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
#include "Element/Element.h";
using namespace std ; 
using namespace std ; 
class JsonElement : public Element {
public : 
    String* Key  ; 
    Element* Value ; 
    JsonElement(String* Key , Element* Value){
        this->Key = Key ; 
        this->Value = Value ; 
    }
    string ToString(){
        return Key->ToString() + " : " + Value->ToString() ;
    }
};

class Json{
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
};

class JsonParser {
    string jsonString ;
public :
    JsonParser(string jsonString){
        this->jsonString = jsonString ;
    }
    Json Parse(){
        
    }

};