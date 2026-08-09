#include <unordered_map>
#include <vector>
#include <string>
#include <fstream>
#include <cstring>
#include <sstream>
#include <atomic>
#include <iostream>
#include <filesystem>

#define WINDOWS "Win"
#define LINUX "Lin"

#define SRC_PATH "&SRC_PATH"
#define RUN_ENV "&RUN_ENV"
#define PATH_SPLITER "&PATH_SPILITER"
#define COMPILER_PATH "&COMPILER_PATH"

std::unordered_map<std::string,int> mapping;
int getId(std::string str,std::string &arg){
    if(str[0]==';'){
        arg="";
        return 0x7fffffff;
    }
    int length=str.find_first_of(' ');
    arg = str.substr(length+1,str.size()-length-1);
    if(mapping.empty()){
        mapping["if"]=0;
        mapping["set"]=1;
        mapping["exec"]=2;
        mapping["include"]=3;
        mapping["make"]=4;
        mapping["readCfg"]=5;
        mapping["delFile"]=6;
        mapping["println"]=7;
        mapping["print"]=8;
        mapping["setConf"]=9;
    }
    return mapping[str.substr(0,length)];
}

void splitToArgvs(std::string &str,std::vector<std::string> &arr){
    std::stringstream *stream =new std::stringstream;
    bool flag=false;
    for(auto &k:str){
        if(k=='\"'){
            if(flag){
                arr.push_back(stream->str());
                flag=false;
            }else {
                flag=true;
            }
        }else if(k==' '){
            if(!flag){
                arr.push_back(stream->str());
            }else{
                *stream<<k;
            }
        }else{
            *stream<<k;
        }
    }
    delete stream;
}

std::unordered_map<std::string,std::string> config;
class ExecuteEntity{
private:
    std::string path;
    std::atomic<int> ptr;
    std::vector<std::pair<int,std::string>> cmd;
    std::fstream *fs=nullptr;
    std::unordered_map<std::string,std::string> var;

    void fillSpliter(std::string&str){
        char c=config[PATH_SPLITER][0];
        for(int i=0;i<str.size();i++){
            if(str[i]=='/'||str[i]=='\\')str[i]=c;
        }
    }
    void readCfg(std::string& c){
        std::fstream fi;
        if(c[0]=='\"'||c[0]=='\''){
            fi.open(c.substr(1,c.length()-1),std::ios::in|std::ios::out|std::ios::app);
        }else{
            fi.open(c,std::ios::in|std::ios::out|std::ios::app);
        }
        std::string si;
        while(std::getline(fi,si)){
            int pos=si.find_first_of('=');
            if(si[pos+1]=='\"'){
                config[si.substr(0,pos)]=si.substr(pos+2,si.size()-pos-3);
            }
            else{
                config[si.substr(0,pos)]=si.substr(pos+1,si.size()-pos-1);
            }
        }
    }
    void cif(std::string&s){
        int flag_equles=s.find_first_of('=');
        if(flag_equles!=s.npos&&s[flag_equles+1]=='='){
            std::string arg1,arg2;

            if(s[0]=='$'){
                arg1=var[s.substr(0,flag_equles)];
            }else if(s[0]=='&'){
                arg1=config[s.substr(0,flag_equles)];
            }else{
                arg1=s.substr(0,flag_equles);
            }


            if(s[flag_equles+2]=='$'){
                arg2=var[s.substr(flag_equles+2)];
            }else if(s[0]=='&'){
                arg2=config[s.substr(flag_equles+2)];
            }else{
                arg2=s.substr(flag_equles+2);
            }


            if(arg1!=arg2){
                while(ptr<cmd.size()){
                    if(cmd.at(ptr).first==0x7fffffff)break;
                    ptr++;
                }
            }
            goto end;
        }
    end:
    }
    //Unfinish
    int cmake(std::string&argv){
        std::vector<std::string> vec;
        splitToArgvs(argv,vec);
        std::vector<std::string> arg;
        if(vec[1]=="C_CPP"){

        }else if(vec[1]=="Rust"){

        }else if(vec[1]=="ASM"){

        }else {
            return 1;
        }
        return 0;
    }

    std::string replaceVar(std::string&str){
        std::stringstream*st=new std::stringstream;
        int startPos = -1;
        char c=config[PATH_SPLITER][0];
        for(int i=0;i<str.size();i++){
            if(str[i]=='&'){
                if(startPos!=-1){
                    *st<<config[str.substr(startPos,i-startPos)];
                    startPos=-1;
                }else startPos=i;
            }else if(str[i]=='$'){
                if(startPos!=-1){
                    *st<<var[str.substr(startPos,i-startPos)];
                    startPos=-1;
                }else startPos=i;
            }else if(startPos==-1){
                if(str[i]=='/'||str[i]=='\\')*st<<c;
                else *st<<str[i];
            }
        }
        std::string tmp;
        tmp=st->str();
        delete st;
        return tmp;
    }
    
    void run(){
        std::string c;
        while(ptr<cmd.size()){
            c=cmd.at(ptr).second;
            std::string val;
            switch(cmd.at(ptr).first){
            case 0:{
                //该命令if分支，可用
                cif(c);
                break;
            }
            case 1:{
                //set，可用
                int base=c.find_first_of('=');
                val=c.substr(base+1);
                var[c.substr(0,base)]=replaceVar(val);
                break;
            }
            case 2:{
                //exec 可用
                system(replaceVar(c).c_str());
                break;
            }
            case 3:{
                //include 测试
                std::string stri=c.substr(1,c.size()-2);
                ExecuteEntity *entity=new ExecuteEntity(config[SRC_PATH]+replaceVar(stri));
                entity->startRun();
                delete entity;
                break;
            }
            case 4:{
                if(cmake(c)){
                    std::cout<<"Arguement Error!"<<" at line "<<ptr;
                }
                break;
            }
            case 5:{
                std::string stri=replaceVar(c);
                readCfg(stri);
                break;
            }
            case 6:{
                //delFile 可用
                std::string stri=replaceVar(c);
                std::filesystem::remove(stri);
                break;
            }
            case 7:{
                //println 可用
                std::cout<<replaceVar(c);
                std::cout<<std::endl;
                break;
            }
            case 8:{
                //print 可用
                std::cout<<replaceVar(c);
                break;
            }
            case 9:{
                int base=c.find_first_of('=');
                val=c.substr(base+1);
                config["&"+c.substr(0,base)]=replaceVar(val);
            }
            }
            ptr++;
        }
    }
public:
    ExecuteEntity(std::string path){
        if(path[0]=='\"')
            this->path=path.substr(1,path.size()-2);
        else 
            this->path=path;
        ptr=0;
        fs = new std::fstream();
        fs->open(this->path,std::ios::app|std::ios::in|std::ios::out);
    }
    ~ExecuteEntity(){
        if(fs->is_open())fs->close();
        if(fs)delete fs;
        fs=nullptr;
    }
    void startRun(){
        std::string line;
        while(std::getline(*this->fs,line)){
            if(line[0]=='#')continue;
            std::pair<int,std::string> par;
            par.first=getId(line,par.second);
            cmd.push_back(par);
        }
        run();
    }
};
void initConfig(char*runPath){
    if(std::filesystem::exists("/bin")){
        config[RUN_ENV]=LINUX;
        config[PATH_SPLITER]="/";
    }else{
        config[RUN_ENV]=WINDOWS;
        config[PATH_SPLITER]="\\";
    }
    std::string path=runPath;
    path=path.substr(path.find_last_of('/')+1+path.find_last_of('\\'));
    config[SRC_PATH]=path;
}
int main(int argc,char**argv){
    ExecuteEntity *exec=new ExecuteEntity(argv[1]);
    exec->startRun();
    delete exec;
    system("pause");
}