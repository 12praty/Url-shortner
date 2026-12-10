#include "UrlShortener.h"
#include <fstream>
#include <sstream>
#include <string>
using namespace std;


UrlShortener::UrlShortener(){
    load();
}
string UrlShortener::base62Encoding(int num){
    string chars;

    for (int i='a';i<='z';i++){
        chars+=i;
    }
    for (int i='A';i<='Z';i++){
        chars+=i;
    }

    for (int i='0';i<='9';i++){
        chars+=i;
    }
    string result;
    if(num==0){
        return "0";
    }
    while(num>0){
        result=chars[num%62]+result;
        num/=62;

    }
    return result;
}

string UrlShortener::shorten(const string& longUrl){
    // Generate a short code
    string code;
    do {
        code = base62Encoding(counter++);
    } while (url.find(code) != url.end());
    url[code] = longUrl;
    save();
    return code;
}

string UrlShortener::resolve(const string& code){
    // Look up the original URL from the short code
    auto it = url.find(code);
    if (it != url.end()) {
        return it->second;
    }
    return "";
}

void UrlShortener::save(){
    ofstream outfile(filename);
    for(auto& pair:url){
        outfile<<pair.first<<","<<pair.second<<"\n";
    }
}
void UrlShortener::load(){
    ifstream infile(filename);
    if(!infile){
        return;
    }
    string line;
    while(getline(infile,line)){
        stringstream ss(line);
        string code,longUrl;
        getline(ss,code,',');
        getline(ss,longUrl);
        if(!code.empty() && !longUrl.empty()){
            url[code]=longUrl;
        }

    }
}
