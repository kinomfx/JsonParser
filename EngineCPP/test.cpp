#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
#include "Element/Element.h"
using namespace std ; 
void SkipWhitespace(const string& text, int& i) {
    while (i < text.size() &&
           (text[i] == ' '  || text[i] == '\n' ||
            text[i] == '\t' || text[i] == '\r')) {
        ++i;
    }
}
Element* ParseArray(const string& jsonStr , int&i);
Element* ParseArrayOfArrays(const string& jsonStr , int&i);
bool ParseBoolean(const string& jsonStr, int& i) {
    if (jsonStr.compare(i, 4, "true") == 0) {
        i += 4;
        return true;
    }

    if (jsonStr.compare(i, 5, "false") == 0) {
        i += 5;
        return false;
    }

    throw runtime_error("Expected 'true' or 'false'");
}
int ParseInteger(const string& jsonStr , int&i){
    cout<<"Found Integer Start : "<<jsonStr[i]<<endl ;
    string str = "" ; 
    while(jsonStr[i] >= '0' && jsonStr[i] <= '9'){
        str+= jsonStr[i] ; 
        i++ ; 
    }
    cout<<"Found Integer : "<<str<<endl ;
    cout<<"Found Integer End : "<<jsonStr[i]<<endl ;
    return stoi(str);
}
Element* ParseString(const string& jsonStr , int&i){
    cout<<"Found String Start : "<<jsonStr[i]<<endl ;
    i++ ; 
    string str = "" ; 
    while(jsonStr[i] != '"'){
        str+= jsonStr[i] ; 
        i++ ; 
    }
    cout<<"Found String : "<<str<<endl ;
    cout<<"Found String End : "<<jsonStr[i]<<endl ;
    i++ ; 
    return new String(str) ;
}
Element* ParseArrayOfStrings(const string& jsonStr , int&i){
    //here for now lets consider 1 D array only 
    vector<Element*>vec ;
   
    while(jsonStr[i] != ']'){
        if(jsonStr[i] == '"'){
            vec.push_back(ParseString(jsonStr , i)) ;
        }
        while(jsonStr[i] == ',' || jsonStr[i] == ' ' || jsonStr[i] == '\n' || jsonStr[i] == '\t'){
            i++ ; 
        }
    }
    i++;
    return new Array(vec);
}
#include <stdexcept>

Element* ParseObject(const string& jsonStr, int& i) {
    if (i >= jsonStr.size() || jsonStr[i] != '{') {
        throw runtime_error(
            "Expected ',' or '}' at index " + to_string(i) +
            ". Remaining input: " + jsonStr.substr(i, 40)
        );
    }

    ++i; // Consume '{'.
    SkipWhitespace(jsonStr, i);

    vector<JsonElement*> elements;

    // Empty object: {}
    if (i < jsonStr.size() && jsonStr[i] == '}') {
        ++i;
        return new Json(elements);
    }

    while (true) {
        // Parse the key.
        if (i >= jsonStr.size() || jsonStr[i] != '"') {
            throw runtime_error("Expected a quoted object key");
        }

        Element* key = ParseString(jsonStr, i);
        SkipWhitespace(jsonStr, i);

        // Require the colon.
        if (i >= jsonStr.size() || jsonStr[i] != ':') {
            throw runtime_error("Expected ':' after object key");
        }

        ++i;
        SkipWhitespace(jsonStr, i);

        if (i >= jsonStr.size()) {
            throw runtime_error("Expected a value");
        }

        // Parse exactly one value.
        Element* value = nullptr;

        if (jsonStr[i] == '"') {
            value = ParseString(jsonStr, i);
        } else if (jsonStr[i] == '{') {
            value = ParseObject(jsonStr, i);
        } else if (jsonStr[i] == '[') {
            value = ParseArray(jsonStr, i);
        } else if (jsonStr[i] == 't' || jsonStr[i] == 'f') {
            value = new Boolean(ParseBoolean(jsonStr, i));
        } else if (jsonStr[i] >= '0' && jsonStr[i] <= '9') {
            value = new Integer(ParseInteger(jsonStr, i));
        } else {
            throw runtime_error("Unsupported or invalid value");
        }

        if (value == nullptr) {
            throw runtime_error("Value parsing failed");
        }

        elements.push_back(new JsonElement(key, value));
        SkipWhitespace(jsonStr, i);

        if (i >= jsonStr.size()) {
            throw runtime_error("Expected '}'");
        }

        if (jsonStr[i] == '}') {
            ++i; // Consume this object's closing brace.
            return new Json(elements);
        }

        if (jsonStr[i] != ',') {
            throw runtime_error("Expected ',' or '}'");
        }

        ++i; // Consume ',' before the next member.
        SkipWhitespace(jsonStr, i);
    }
}
// ParseArray() has already consumed '['.
Element* ParseArrayOfObjects(const string& jsonStr, int& i) {
    vector<Element*> vec;

    while (true) {
        SkipWhitespace(jsonStr, i);

        // ParseObject checks that the next character is '{'.
        vec.push_back(ParseObject(jsonStr, i));
        SkipWhitespace(jsonStr, i);

        if (i >= jsonStr.size()) {
            throw runtime_error("Expected ']'");
        }

        if (jsonStr[i] == ']') {
            ++i;
            return new Array(vec);
        }

        if (jsonStr[i] != ',') {
            throw runtime_error("Expected ',' or ']'");
        }

        ++i; // Consume comma.
    }
}
Element* ParseArrayOfArrays(const string& jsonStr , int&i){
    //here for now lets consider 1 D array only 
    vector<Element*>vec ;
    while(jsonStr[i] != ']'){
        if(jsonStr[i] == '['){
            vec.push_back(ParseArray(jsonStr , i)) ;
        }
        while(jsonStr[i] == ',' || jsonStr[i] == ' ' || jsonStr[i] == '\n' || jsonStr[i] == '\t'){
            i++ ; 
        }
    }
    i++;
    return new Array(vec);
}

// ParseArray() has already consumed '['.
Element* ParseArrayOfBooleans(const string& jsonStr, int& i) {
    vector<Element*> vec;

    while (true) {
        SkipWhitespace(jsonStr, i);

        if (i >= jsonStr.size()) {
            throw runtime_error("Expected a boolean");
        }

        vec.push_back(new Boolean(ParseBoolean(jsonStr, i)));
        SkipWhitespace(jsonStr, i);

        if (i >= jsonStr.size()) {
            throw runtime_error("Expected ']'");
        }

        if (jsonStr[i] == ']') {
            ++i;
            return new Array(vec);
        }

        if (jsonStr[i] != ',') {
            throw runtime_error("Expected ',' or ']'");
        }

        ++i; // Consume comma.
    }
}
Element* ParseArrayOfIntegers(const string& jsonStr , int&i){
    //here for now lets consider 1 D array only 
    vector<Element*>vec ; 
    while(jsonStr[i]!=']'){
        vec.push_back(new Integer(ParseInteger(jsonStr , i)));
        // here there will be commas or spaces 
        while(jsonStr[i] == ',' || jsonStr[i] == ' ' || jsonStr[i] == '\n' || jsonStr[i] == '\t'){
            i++ ; 
        }
    }
    i++;
    return new Array(vec); 
}
Element* ParseArray(const string& jsonStr , int&i){
    i++;
    SkipWhitespace(jsonStr , i) ;
    if(jsonStr[i] == '"'){
        return ParseArrayOfStrings(jsonStr , i) ;
    }
    if(jsonStr[i] == '{'){
        return ParseArrayOfObjects(jsonStr , i) ;
    }
    if(jsonStr[i] == '['){
        return ParseArrayOfArrays(jsonStr , i) ;
    }
    if(jsonStr[i] == 't' || jsonStr[i] == 'f'){
        return ParseArrayOfBooleans(jsonStr , i) ;
    }
    if(jsonStr[i] >= '0' && jsonStr[i] <= '9'){
        return ParseArrayOfIntegers(jsonStr , i) ;
    }
}


Element* Parse(const string& jsonStr , int& i ){
    if(i >= jsonStr.size()) return nullptr;
    if(jsonStr[i] == '{'){
        cout<<"Found Object Start : "<<jsonStr[i]<<endl ;
        SkipWhitespace(jsonStr, i);
        return ParseObject(jsonStr , i) ;
        
    }
    if(jsonStr[i] == ' ' || jsonStr[i] == '\n' || jsonStr[i] == '\t'){
        cout<<"Found Space : "<<jsonStr[i]<<endl ;
        i++ ; 
        return nullptr;
    }
}
int main(){
    string str = R"({
  "name": "John",
  "nickname": "",
  "age": 30,
  "score": 0,
  "active": true,
  "isStudent": false,
  "courses": ["Math", "Science", "History"],
  "numbers": [10, 20, 30],
  "flags": [true, false, true],
  "address": {
    "street": "123 Main St",
    "city": "New York",
    "zip": "10001"
  },
  "users": [
    {"name": "Alice", "age": 25},
    {"name": "Bob", "age": 28}
  ],
  "matrix": [[1, 2], [3, 4]],
  "outer": {
    "inner": {
      "value": 42
    }
  },
  "lastField": "Reached the end"
})";
    cout<<"Json String : "<<str<<endl ;

    try{
        int i = 0;
        Element* root = Parse(str, i);

        if (root) {
            cout << "Parsed Element: " << root->ToString() << endl;
        }
    }catch (const std::exception& error) {
        cerr << "Parse error: " << error.what() << endl;
    }
}