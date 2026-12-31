#include <unordered_map>
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
#include <vector>
class Pool{
public:
    Pool(){
        
    }
    std::vector<Task*> tasks;
    void addTask(Task* task){
        tasks.push_back(task);
    }
    void run(){
        
    }
};
class Task{
public:
    std::vector<std::string> source;
    std::string compiler;
    std::string pre_command;
    std::string post_command;
    std::string output;
    Task* parent;
    void run(){
        std::stringstream command;
        command<<compiler<<' ';
        command<<pre_command;
        command<<" -o "<<output;
        for (auto&v:source)
            command<<' '<<v;
        command<<post_command;
    }
};

class Shell{
public:
    std::unordered_map<std::string,std::string> variable;
    Shell* parent;
    void run(std::fstream& f);
    Shell(Shell* parent,std::string &path):parent(parent){
        std::fstream f(path);
        if(!f.is_open()){
            std::cerr << "File not found." << std::endl;
            exit(1);
        }
        run(f);
    }
    std::string &getVariable(std::string& name);
};

std::unordered_map<std::string,std::function<void(Shell*)>>func;

void task_new(Shell* task){
    
}
void Shell::run(std::fstream& f){
    std::string line;
    while(std::getline(f,line)){
        if(line[0]=='@'){
            
        }
    }
}
std::string& Shell::getVariable(std::string& name){
    if(variable.find(name)!=variable.end())
        return variable[name];
    if(parent!=nullptr)
        return parent->getVariable(name);
    return "";
}

//Global variable
bool debugMode=false;
std::vector<std::string> config;

void make(std::string& file){
    if(config.empty()){
        std::fstream f(file);
        if(!f.is_open()){
            std::cerr << "File not found." << std::endl;
            exit(1);
        }
        std::string line;
        while(std::getline(f,line)){
            if(line[0]!='//')
                config.push_back(line);
        }
    }
    for(auto& line:config){
        if(line[0]=="#"){

        }
    }
}
void clean(std::string& file){
    if(config.empty()){
        std::fstream f(file);
        if(!f.is_open()){
            std::cerr << "File not found." << std::endl;
            exit(1);
        }
        std::string line;
        while(std::getline(f,line)){
            if(line[0]!='#')
                config.push_back(line);
        }
    }
}
void run(std::string& file){
    
}
int main(int argc, char* argv[]){
    if(argc <2 ){
        std::cerr << "Please use a argument" << std::endl;
        return 1;
    }
    std::string file="makeconfig";
    if(argc>3){
        for(int i=2;i<argc;i++){
            if(strcmpA(argv[i],"-f")==0){
                if(i+1<argc)
                    file=argv[i+1];
                    i++;
                else{
                    std::cerr << "Please use a file path after -f." << std::endl;
                    exit(1);
                }
            }
            if(strcmpA(argv[i],"-d")==0||strcmpA(argv[i],"--debug")==0){
                debugMode=true;
            }
        }
    }
    if(strcmpA(argv[1],"make")==0){
        make(file);
    }else if(strcmpA(argv[1],"clean")==0){
        clean(file);
    }else if(strcmpA(argv[1],"help")==0){
        std::cout<<"Usage:[Program] [command] [args...]"<<std::endl
            <<"command:"<<std::endl
            <<"\tmake\t\tMake the project"<<std::endl
            <<"\tclean\t\tClean the project"<<std::endl
            <<"\thelp\t\tShow this help"<<std::endl
            <<"\tversion\t\tShow the program version"<<std::endl
            <<"\trun\t\tAuto make and run the project"<<std::endl
            <<"args:"<<std::endl
            <<"\t-f\t\tUse a specific file"<<std::endl
            <<"\t-d\t\tEnable debug mode"<<std::endl;
    }else if(strcmpA(argv[1],"version")==0){
        std::cout<<"Program version 1.0"<<std::endl;
    }else if(strcmpA(argv[1],"run")==0){
        make(file);
        run(file);
    }else {
        std::cerr << "Please use a valid argument." << std::endl;
        return 1;
    }
}