#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
#include "Element/Element.h";
using namespace std ; 
using namespace std ; 

class JsonParser {
    string jsonString ;
public :
    JsonParser(string jsonString){
        this->jsonString = jsonString ;
    }
    Json* Parse(){
        cout<<"Parsing Json String : "<<jsonString<<endl ;
        Json* json = new Json(vector<JsonElement*>()) ;

        return json ;
    }
};