#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <stack>
#include <queue>
#include <unordered_map>
#include <mutex>

#define IS_LINUX "ISLIUNX"
#define USE_MSVC "USEMSVC"
#define SRC_PATH "SRCPATH"
#define HOLING "HOLING"
#define PATH_SPLITER "PATHSPLITER"
#define VAR_TRUE "T"


void reinit();

bool isTrue(std::string& var){
    return var.size()==0&&var[0]=='T';
}
std::string_view trim(std::string_view str){
    while(str.size()>0&&str[0]==' '){
        str=str.substr(1);
    }
    while(str.size()>0&&str[str.size()-1]==' '){
        str=str.substr(0,str.size()-1);
    }
    return str;
}

std::string rustCompilerPath(){
#ifdef _WIN32
    #include<windows.h>
    #include<userenv.h>
    HANDLE hToken;
    char path[MAX_PATH];
    if(OpenProcessToken(GetCurrentProcess(),TOKEN_QUARY,&hToken)){
        if(GetUserProfileDirectoryA(hToken, path, MAX_PATH)){
            std::string& ret=std::string(path)+std::string("\\.cargo\\bin\\rustc.exe");
            CloseHandle(hToken);
            return ret;
        }else throw std::runtime_error("GetUserProfileDirectoryA failed!");
        CloseHandle(hToken);
        throw std::runtime_error("GetUserProfileDirectoryA failed!");
    }
    else throw std::runtime_error("OpenProcessToken failed!");
#else
    std::string& ret=getenv("HOME")+"/.cargo/bin/rustc";
    return ret;
#endif
}

bool createProcess(std::string& str,std::string& command){
#ifdef _WIN32
    #include <windows.h>
    STARTUPINFO info={0};
    PROCESS_INFORMATION pInfo={0};
    if(CreateProcessA(str.c_str(),command.c_str(),0,0,FALSE,0,0,0,&info,&pInfo)==-1)return -1;
#else
    #include <unistd.h>
    pid_t pid=fork();
    if(pid==-1)return -1;
    if(pid==0){
        execlp(str.c_str(),str.c_str(),command.c_str(),(char*)0);
    }
    
#endif
}

std::unordered_map<std::string, std::string> compilerConfig;
class ExecutePool{
private:
    bool stopFlag=false;
    std::queue<std::string*> executeObjects;
    std::vector<std::string*> state;
    std::vector<std::thread> threads;
    std::thread *thread;
public:
    ExecutePool(){
        for(int i=0;i<8;i++){
            threads.push_back(std::thread([this,i](){
                while(((void*)this->state[i])!=(void*)0xFFFFFFFFFFFFFFFF){
                    if(this->state[i]==0)std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    else {
                        std::string *str=this->state[i];
                        this->state[i]=0;
                        delete str;
                        system(str->c_str());
                    }
                }
            }));
        }
        thread=new std::thread([this](){
            while(!this->stopFlag){
                if(this->executeObjects.empty())std::this_thread::sleep_for(std::chrono::milliseconds(50));
                else{
                    for(int i=0;i<8;i++){
                        if(this->state[i]==0){
                            this->state[i]=this->executeObjects.front();
                            this->executeObjects.pop();
                        }
                    }
                }
            }
        });
    }
    ~ExecutePool(){
        this->stopFlag=true;
        for(int i=0;i<8;i++){
            this->state[i]=(std::string*)0xFFFFFFFFFFFFFFFF;
        }
        while(!executeObjects.empty()){
            std::string *str=executeObjects.front();
            executeObjects.pop();
            delete str;
        }
    }
    void addExecuteObject(std::string obj){
        executeObjects.push(new std::string(obj));
    }
    ExecutePool& operator=(ExecutePool& obj)=delete;
    ExecutePool(ExecutePool& obj)=delete;

};
ExecutePool *executePool;
class Compiler{
protected:
    std::unordered_map<std::string, int> typeToInt={
        {"C_CPP",0},
        {"Rust",1},
        {"ASM",2}
    };
public:
    virtual void compile(std::string& file_name, std::string& output_file_name, std::string& targetType,bool use32bit) = 0;
};

/**
 * CppCompiler类，继承自Compiler类，用于处理C++代码的编译
 * TMD,只支持GCC
 */
class CppCompiler: public Compiler{
private:
    std::string compilerPath;  // 存储编译器的完整路径
    char pathSpliter;          // 路径分隔符，用于处理不同操作系统的路径格式
public:
    // 静态unordered_map，用于存储不同目标类型对应的编译参数
    static std::unordered_map<std::string, std::string> targetType;
    /**
     * 构造函数，初始化编译器路径
     * @param compilerPath 传入的基础编译器路径
     */
    CppCompiler(std::string& compilerPath):compilerPath(compilerPath){
        // 检查路径分隔符配置是否正确
        if(compilerConfig[PATH_SPLITER].size()!=1){
            throw std::runtime_error("PATH_SPLITER is not set or not set correctly");
        }
        // 根据操作系统类型设置完整的编译器路径
        this->compilerPath=compilerPath+compilerConfig[PATH_SPLITER][0]+(isTrue(compilerConfig[IS_LINUX])?"gcc":isTrue(compilerConfig[USE_MSVC])?"cl.exe":"gcc.exe");
    }
    void compile(std::string& sourceFiles, std::string& outputFile, std::string& targetType, bool use32bit) override{
        std::stringstream command;
        command<<compilerPath;
        if(use32bit)command<<" -m32";
        command<<CppCompiler::targetType[targetType]<<sourceFiles<<" -o "<<outputFile;
        executePool->addExecuteObject(command.str());
    }
};
class RustCompiler: public Compiler{
private:
    std::string compilerPath;  // 存储编译器的完整路径
    char pathSpliter;          // 路径分隔符，用于处理不同操作系统的路径格式
public:
    RustCompiler(){
        this->compilerPath=rustCompilerPath();
        pathSpliter=compilerConfig[PATH_SPLITER][0];
    }
    void compile(std::string& sourceFiles, std::string& outputFile, std::string& targetType, bool use32bit) override{
        std::stringstream command;
        command<<compilerPath<<" --crate-type bin "<<sourceFiles<<" -o "<<outputFile;
        if(use32bit)command<<" -m32";
    }
};


class ExecuteObject{
private:
    //文件位置
    std::string file_path;
    //命令行
    std::vector<std::pair<int,std::string>> command;
    //标签的坐标
    std::unordered_map<std::string, int> labelToPos;
    //内部变量
    std::unordered_map<std::string, std::string> variable;
    //if的层次
    std::stack<char> if_level;
    //将%{varname}%或&{configname}&的变量改为变量
    std::string replaceVariable(std::string& stri){
        std::string_view str=std::string_view(stri);
        int starterPos=-1;
        std::stringstream *sstream=new std::stringstream();
        for(int i=0;i<str.size();i++){
            if(str[i]=='%'){
                if(starterPos==-1)starterPos=i;
                else {
                    std::string_view tmp=str.substr(starterPos+1,i-starterPos-1);
                    (*sstream)<<variable[std::string(tmp)];
                    starterPos=-1;
                }
            }else if(str[i]=='&'){
                if(starterPos==-1)starterPos=i;
                else {
                    std::string_view tmp=str.substr(starterPos+1,i-starterPos-1);
                    (*sstream)<<compilerConfig[std::string(tmp)];
                    starterPos=-1;
                }
            }else (*sstream)<<str[i];
        }
    }
    /*
    * 当执行到if时
    * @param line 即所在行数
    */
    void executeIf(int& line){
        //反正又是C++的B特性
        std::string&tmp_1=command[line].second;
        //取等号左右两边
        int equals=tmp_1.find_first_of('=');
        std::string arg1=tmp_1.substr(0,equals);
        std::string arg2=tmp_1.substr(equals+1);

        //处理变量
        arg1=replaceVariable(arg1);
        arg2=replaceVariable(arg2);

        //如果不等于，跳过if
        if(arg1!=arg2){
            //1表示执行else
            if_level.push(1);
            while(true){
                //搜索else或endif并跳行
                if(command[line].first==0||command[line].first==2)break;
                line++;
            }
        }
        //如果等于，不跳过，0表示跳过else
        else{
            if_level.push(0);
        }
    }
    void executeEndIf(){
        //退出if层级
        if_level.pop();
    }
    void executeElse(int& line){
        if(if_level.top()==0){
            while(true){
                if(command[line].first==0)break;
                line++;
            }
        }
    }
    void linkConfig(int& line){
        std::string& tmp_1=command[line].second;
        std::string path=replaceVariable(tmp_1);
        ExecuteObject exe(path);
        exe.startRun();
    }
    void executeGoto(int& line){
        std::string& tmp_1=command[line].second;
        line=labelToPos[tmp_1];
    }
    void executeSet(int& line){
        std::string& tmp_1=command[line].second;
        std::string_view cmd=std::string_view(tmp_1);
        int equals=cmd.find_first_of('=');
        std::string arg1=std::string(cmd.substr(0,equals));
        arg1=replaceVariable(arg1);
        std::string arg2=std::string(cmd.substr(equals+1));
        arg2=replaceVariable(arg2);
        variable[arg1]=arg2;
    }
    void executeSetConfig(int& line){
        std::string& tmp_1=command[line].second;
        std::string_view cmd=std::string_view(tmp_1);
        int equals=cmd.find_first_of('=');
        std::string arg1=std::string(cmd.substr(0,equals));
        arg1=replaceVariable(arg1);
        std::string arg2=std::string(cmd.substr(equals+1));
        arg2=replaceVariable(arg2);
        compilerConfig[arg1]=arg2;
    }
    void executeExec(int& line){
        system(command[line].second.c_str());
    }
    void executePSNew(int& line){

    }
    void startRun(){
        int p=0;
        while(p<command.size()){
            switch(command[p].first){
            case 0:
                this->executeEndIf();
                break;
            case 1:
                this->executeIf(p);
                break;
            case 2:
                this->executeElse(p);
                break;
            case 3:
                this->linkConfig(p);
                break;
            case 4:
                break;
            case 5:
                this->executeGoto(p);
                break;
            case 6:
                this->executeSet(p);
                break;
            case 7:
                this->executeSetConfig(p);
            default:
                std::cout<<"Error at file: "<<file_path<<",line: "<<p<<",info: Unknown command!";
                exit(0);
            }
        }
    }
public:
    static std::unordered_map<std::string, int> commandToInt;
    ExecuteObject(std::string& file_name):file_path(file_path){
        std::fstream file(file_name,std::ios::in);
        if(!file.is_open())throw std::runtime_error("file not found!");
        std::string line;
        while(std::getline(file,line)){
            if(line[0]=='#')continue;
            std::pair<int,std::string> temp;
            temp.first=commandToInt[line.substr(0,line.find_first_of(' '))];
            temp.second=line.substr(line.find_first_of(' ')+1);
            if(temp.first==4){
                labelToPos[temp.second]=command.size();
                continue;
            }
            command.push_back(temp);
        }
    }
    ExecuteObject(ExecuteObject& other)=delete;
    ExecuteObject& operator=(ExecuteObject& other)=delete;
    ~ExecuteObject(){
        command.clear();
        variable.clear();
        labelToPos.clear();
        while(!if_level.empty())if_level.pop();
    }
};

void reinit(){
    if(isTrue(compilerConfig[USE_MSVC])){
        CppCompiler::targetType["BootFile"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -m32 -fno-exceptions -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e efi_main -Wl,--subsystem,10 ";
        CppCompiler::targetType["KernelDriver"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-exceptions -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs  -e _es_InitCallbackMain ";
        CppCompiler::targetType["KernelExecutable"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-exceptions -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e _es_PreKernelMain ";
        CppCompiler::targetType["DeviceKernelDriver"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-exceptions -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e _es_PreDeviceMain ";
        CppCompiler::targetType["UserDynmicImportLibrary"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-exceptions -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e _es_PreDilLib ";
        CppCompiler::targetType["UserExecutable"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-exceptions -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e _es_PreUserMain ";
    }else{
        //未完成
        auto str=" /nologo /GS- /Gs9999999 /GR- /D_HAS_EXCEPTIONS=0 /D"+compilerConfig[HOLING]+" /I "+compilerConfig[SRC_PATH]+" /link /NOLOGO /NODEFAULTLIB /SUBSYSTEM:10 /BASE:0x0 /ENTRY:efi_main ";
        CppCompiler::targetType["BootFile"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -m32 -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e efi_main -Wl,--subsystem,10 ";
        CppCompiler::targetType["KernelDriver"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs  -e _es_InitCallbackMain ";
        CppCompiler::targetType["KernelExecutable"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e _es_PreKernelMain ";
        CppCompiler::targetType["DeviceKernelDriver"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e _es_PreDeviceMain ";
        CppCompiler::targetType["UserDynmicImportLibrary"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e _es_PreDilLib ";
        CppCompiler::targetType["UserExecutable"]=" -I"+compilerConfig[SRC_PATH]+" -D"+compilerConfig[HOLING]+" -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs -e _es_PreUserMain ";
    }
}

void init(char* sourcePath){
    std::string source=sourcePath;
    compilerConfig[SRC_PATH]=source.substr(0,source.find_last_of('/')+1+source.find_last_of('\\'));
    reinit();
    ExecuteObject::commandToInt={
        {"endif",0},
        {"if",1},
        {"else",2},
        {"linkConfig",3},
        {"label",4},
        {"goto",5},
        {"set",6},
        {"setConfig",7},
        {"exec",8},
        {"psnew",9},
        {"read",10},
        {"write",11},
        {"delete",12},
        {"print",13},
        {"make",14}
    };
}
int main(int argc, char** argv){
    init(argv[0]);
    return 0;
}