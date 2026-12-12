#include <unordered_map>
#include <vector>
#include <string>
#include <fstream>
#include <cstring>
#include <sstream>
#include <atomic>
#include <iostream>
#include <filesystem>
#include <mutex>

#define WINDOWS "Win"
#define LINUX "Lin"

#define SRC_PATH "&SRC_PATH"
#define RUN_ENV "&RUN_ENV"
#define C_COMPILER "&C_COMPILER"
#define HOLING "&DEFAULT_HOLING"
#define PATH_SPLITER "&PATH_SPILITER"
#define COMPILER_PATH "&COMPILER_PATH"

typedef void (*MakeFunc)(std::string &, std::string &, int);
// 命令映射
std::unordered_map<std::string, int> mapping;
// 根据命令行生成id
int getId(std::string str, std::string &arg)
{
    if (str[0] == ';')
    {
        arg = "";
        return 0x7fffffff;
    }
    int length = str.find_first_of(' ');
    arg = str.substr(length + 1, str.size() - length - 1);
    if (mapping.empty())
    {
        mapping["if"] = 0;
        mapping["set"] = 1;
        mapping["exec"] = 2;
        mapping["include"] = 3;
        mapping["make"] = 4;
        mapping["readCfg"] = 5;
        mapping["delFile"] = 6;
        mapping["println"] = 7;
        mapping["print"] = 8;
        mapping["setConf"] = 9;
    }
    return mapping[str.substr(0, length)];
}
// 将命令行按空格和引号分割命令
void splitToArgvs(std::string &str, std::vector<std::string> &arr)
{
    std::stringstream *stream = new std::stringstream;
    bool flag = false;
    for (auto &k : str)
    {
        if (k == '\"')
        {
            if (flag)
            {
                arr.push_back(stream->str());
                flag = false;
            }
            else
            {
                flag = true;
            }
        }
        else if (k == ' ')
        {
            if (!flag)
            {
                arr.push_back(stream->str());
            }
            else
            {
                *stream << k;
            }
        }
        else
        {
            *stream << k;
        }
    }
    delete stream;
}
// 全局配置
std::unordered_map<std::string, std::string> config;
// C/C++的编译函数
void execMakeC(std::string &sourceFile, std::string &output, int compilerType)
{
    std::stringstream command;
    if (config[C_COMPILER] == "gcc")
    {
        // GCC编译方式
        if (config[RUN_ENV] == WINDOWS)
        {
            command << config[COMPILER_PATH] << '\\' << "gcc.exe";
        }
        else
        {
            command << config[COMPILER_PATH] << '/' << "gcc";
        }
        command << " -I" << config[SRC_PATH];
        command << " -D " << config[HOLING];
        command << " -O2";
        switch (compilerType)
        {
        case 0:
        {
            // 编译efi文件
            command << " -m32";
            command << " -fno-builtin -fnostdinc -fnostdlib ";
            command << "-e efi_main -Wl,--subsystem,10";
        }
        case 1:
        {
            // 编译驱动，基于回调
            command << " -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs";
            command << " -e _es_InitCallbackMain";
        }
        case 2:
        {
            // 编译内核程序
            command << " -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs";
            command << " -e _es_PreKernelMain";
        }
        case 3:
        {
            // 编译设备驱动
            command << " -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs";
            command << " -e _es_PreDeviceMain";
        }
        case 4:
        {
            // 编译一般动态导入库
            command << " -e _es_PreDilLib";
        }
        case 5:
        {
            // 编译普通程序
        }
        }
        command << " -o " << output;
        for (auto &v : sourceFile)
            command << v;
        system(command.str().c_str());
    }
    else
    {
        command << config[COMPILER_PATH] << '\\' << "cl.exe";
        command << " -I" << config[SRC_PATH];
        command << " -D" << config[HOLING];
        switch (compilerType)
        {
        case 0:
        {
            command << " -m32";
            command << " -fno-builtin -fnostdinc -fnostdlib ";
            command << "-e efi_main -Wl,--subsystem,10";
        }
        case 1:
        {
            command << " -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs";
            command << " -e __unusedMain";
        }
        case 2:
        {
            command << " -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs";
            command << " -e _es_PreKernelMain";
        }
        case 3:
        {
            command << " -fno-builtin -fnostdinc -fnostdlib -fnostartfiles -fnodefaultlibs";
            command << " -e _es_PreDeviceMain";
        }
        case 4:
        {
            command << " -e _es_PreDilLib";
        }
        case 5:
        {
        }
        }
        for (auto &v : sourceFile)
            command << v;
        system(command.str().c_str());
    }
}
// Rust编译
void execMackRust(std::string &sourceFile, std::string &output, int compilerType) {}
// ASM编译函数
void execMakeASM(std::string &sourceFile, std::string &output, int compilerType) {}

/*
 * 搜索自p开始的下一个空格（无引号）或下一个引号，返回basicPtr到目标的距离的新字串
 */
std::string findNext(const std::string &str, int startIdx)
{
    if (startIdx < 0 || startIdx >= static_cast<int>(str.size()))
    {
        throw std::out_of_range("startIdx is out of bounds.");
    }

    int currentIdx = startIdx;

    if (str[startIdx] == '\"')
    {
        currentIdx++; // 跳过起始引号
        while (currentIdx < static_cast<int>(str.size()))
        {
            if (str[currentIdx] == '\"')
            {
                return str.substr(startIdx + 1, currentIdx - startIdx - 1);
            }
            currentIdx++;
        }
        throw std::runtime_error("Cannot find matching \".");
    }
    else
    {
        while (currentIdx < static_cast<int>(str.size()))
        {
            if (str[currentIdx] == ' ')
            {
                return str.substr(startIdx, currentIdx - startIdx);
            }
            currentIdx++;
        }
        return str.substr(startIdx, currentIdx - startIdx);
    }
}

/*
 * arg -> in:传入函数
 * language -> out: 编译器  0->execMakeC; 1->execMakeRust; 2->execMakeASM
 * sourceFile -> out: 编译源文件，空格分开
 * outputFile -> out: 输出文件
 * targetType ->out: 编译类型  0->EFI文件; 1->内核驱动; 2->内核程序; 3->设备驱动; 4->动态导入库; 5->一般程序; 6->std库编译
 */
void searchArgv(const std::string &arg, int &language, std::string &sourceFile, std::string &outputFile, int &targetType)
{
    // 静态常量映射表，只初始化一次，线程安全且无锁（C++11保证）
    static const std::unordered_map<std::string, int> compilerStrToInt = {
        {"BootFile", 0},
        {"KernelDriver", 1},
        {"KernelExecutable", 2},
        {"DeviceKernelDriver", 3},
        {"UserDynamicImportLibrary", 4},
        {"UserExecutable", 5}};

    for (size_t i = 0; i < arg.size(); ++i)
    {
        if (arg[i] == '-')
        {
            // 防止 '-' 是字符串末尾导致越界
            if (i + 1 >= arg.size())
                break;
            char opt = arg[++i];

            // 跳过选项字母与参数之间的空格（假设格式为 "-o file"）
            if (i + 1 < arg.size() && arg[i + 1] == ' ')
            {
                ++i;
            }

            switch (opt)
            {
            case 'o':
            {
                outputFile = findNext(arg, i + 1);
                i += outputFile.size();
                break; // 必须添加 break 防止贯穿
            }
            case 't':
            {
                std::string tmp = findNext(arg, i + 1);
                auto it = compilerStrToInt.find(tmp);
                if (it != compilerStrToInt.end())
                {
                    targetType = it->second;
                }
                else
                {
                    throw std::runtime_error("Target type: " + tmp + " undefined.");
                }
                i += tmp.size();
                break;
            }
            case 'c':
            {
                std::string tmp = findNext(arg, i + 1);
                if (tmp == "C_CPP")
                    language = 0;
                else if (tmp == "Rust")
                    language = 1;
                else if (tmp == "ASM")
                    language = 2;
                else
                    throw std::runtime_error("Language: " + tmp + " undefined.");
                i += tmp.size();
                break;
            }
            case 'f':
            {
                sourceFile = findNext(arg, i + 1);
                i += sourceFile.size();
                break;
            }
            default:
                break; // 忽略不识别的选项
            }
        }
    }
}

/**
 * @brief 执行实体类，用于解析和执行脚本命令
 */
class ExecuteEntity
{
private:
    std::string path;                                 // 脚本文件路径
    std::atomic<int> ptr;                             // 当前执行命令的指针
    std::vector<std::pair<int, std::string>> cmd;     // 存储命令及其类型的容器
    std::fstream *fs = nullptr;                       // 文件流指针
    std::unordered_map<std::string, std::string> var; // 变量存储容器

    /**
     * @brief 读取配置文件
     * @param c 配置文件路径
     */
    void readCfg(std::string &c)
    {
        std::fstream fi;
        if (c[0] == '\"' || c[0] == '\'')
        {
            fi.open(c.substr(1, c.length() - 1), std::ios::in | std::ios::out | std::ios::app);
        }
        else
        {
            fi.open(c, std::ios::in | std::ios::out | std::ios::app);
        }
        std::string si;
        while (std::getline(fi, si))
        {
            int pos = si.find_first_of('=');
            if (si[pos + 1] == '\"')
            {
                config[si.substr(0, pos)] = si.substr(pos + 2, si.size() - pos - 3);
            }
            else
            {
                config[si.substr(0, pos)] = si.substr(pos + 1, si.size() - pos - 1);
            }
        }
    }
    void readCfg(const std::string &filePath)
    {
        // 剥离首尾引号，避免 substr 引起的深拷贝
        std::string_view pathView(filePath);
        if (pathView.size() >= 2 && (pathView.front() == '\"' || pathView.front() == '\'') && pathView.back() == pathView.front())
        {
            pathView = pathView.substr(1, pathView.size() - 2);
        }

        // 仅以读取模式打开，避免隐式创建文件
        std::fstream file(std::string(pathView), std::ios::in);
        if (!file.is_open())
        {
            throw std::runtime_error("Failed to open configuration file: " + std::string(pathView));
        }

        std::string line;
        while (std::getline(file, line))
        {
            // 去除可能干扰解析的行首行尾空格
            std::string_view lineView(line);
            while (!lineView.empty() && std::isspace(lineView.front()))
                lineView.remove_prefix(1);
            while (!lineView.empty() && std::isspace(lineView.back()))
                lineView.remove_suffix(1);

            // 跳过空行和注释行（假设以 # 或 ; 开头）
            if (lineView.empty() || lineView.front() == '#' || lineView.front() == ';')
            {
                continue;
            }

            size_t pos = lineView.find('=');
            if (pos == std::string_view::npos)
                continue; // 忽略没有等号的行

            std::string_view key = lineView.substr(0, pos);
            std::string_view value = lineView.substr(pos + 1);

            // 剥离 value 首尾的引号
            if (value.size() >= 2 && ((value.front() == '\"' && value.back() == '\"') || (value.front() == '\'' && value.back() == '\'')))
            {
                value = value.substr(1, value.size() - 2);
            }

            // 移除 key 和 value 多余的空格
            while (!key.empty() && std::isspace(key.back()))
                key.remove_suffix(1);
            while (!value.empty() && std::isspace(value.front()))
                value.remove_prefix(1);

            // string_view 转换为 string 存入 config
            config[std::string(key)] = std::string(value);
        }
    }

    /**
     * @brief 条件判断处理函数
     * @param s 条件判断字符串
     */
    void cif(std::string &s)
    {
        int flag_equles = s.find_first_of('=');

        std::string var1 = s.substr(0, flag_equles - 1);
        std::string var2 = s.substr(flag_equles + 2);

        if (flag_equles != s.npos && s[flag_equles + 1] == '=')
        {
            std::string arg1, arg2;

            if (s[0] == '$')
            {
                arg1 = var[var1];
            }
            else if (s[0] == '&')
            {
                arg1 = config[var1];
            }
            else
            {
                arg1 = var1;
            }

            if (s[flag_equles + 2] == '$')
            {
                arg2 = var[var2];
            }
            else if (s[0] == '&')
            {
                arg2 = config[var2];
            }
            else
            {
                arg2 = var2;
            }

            if (arg1 != arg2)
            {
                while (ptr < cmd.size())
                {
                    if (cmd.at(ptr).first == 0x7fffffff)
                        break;
                    ptr++;
                }
            }
            goto end;
        }
    end:
    }
    void cif(const std::string& s) {
    size_t eq_pos = s.find("==");
    if (eq_pos == std::string::npos) return; // 若非条件判断语句，直接返回

    // 提取左右两侧的键名视图，避免深拷贝
    std::string_view key1_view(s.c_str(), eq_pos);
    std::string_view key2_view(s.c_str() + eq_pos + 2, s.size() - eq_pos - 2);

    // 动态剥离键名首尾空格
    auto trim = [](std::string_view& sv) {
        while (!sv.empty() && std::isspace(sv.front())) sv.remove_prefix(1);
        while (!sv.empty() && std::isspace(sv.back())) sv.remove_suffix(1);
    };
    trim(key1_view);
    trim(key2_view);

    std::string arg1, arg2;

    // 解析左侧值
    if (!key1_view.empty() && key1_view.front() == '$') {
        key1_view.remove_prefix(1);
        arg1 = var[std::string(key1_view)];
    } else if (!key1_view.empty() && key1_view.front() == '&') {
        key1_view.remove_prefix(1);
        arg1 = config[std::string(key1_view)];
    } else {
        arg1 = std::string(key1_view);
    }

    // 解析右侧值 (修复了原代码 s[0]=='&' 的严重逻辑错误)
    if (!key2_view.empty() && key2_view.front() == '$') {
        key2_view.remove_prefix(1);
        arg2 = var[std::string(key2_view)];
    } else if (!key2_view.empty() && key2_view.front() == '&') {
        key2_view.remove_prefix(1);
        arg2 = config[std::string(key2_view)];
    } else {
        arg2 = std::string(key2_view);
    }

    // 若不相等，跳过该代码块直到遇到结束标记
    if (arg1 != arg2) {
        while (ptr < cmd.size()) {
            if (cmd[ptr].first == 0x7fffffff) break;
            ptr++;
        }
    }
}

    /**
     * @brief 编译构建函数
     * @param argv 构建参数
     * @return 返回执行状态
     */
    int cmake(std::string &argv)
    {
        static MakeFunc func[3] = {execMakeC, execMackRust, execMakeASM};
        int compiler = -1;
        int compilerType = -1;
        std::string sourceFile;
        std::string outputFile = "";
        searchArgv(argv, compiler, sourceFile, outputFile, compilerType);
        func[compiler](sourceFile, outputFile, compilerType);
        return 0;
    }

    /**
     * @brief 替换字符串中的变量
     * @param str 需要处理的字符串
     * @return 替换变量后的字符串
     */
    std::string replaceVar(std::string &str)
    {
        std::stringstream *st = new std::stringstream;
        int startPos = -1;
        char c = config[PATH_SPLITER][0];
        for (int i = 0; i < str.size(); i++)
        {
            if (str[i] == '&')
            {
                if (startPos != -1)
                {
                    *st << config[str.substr(startPos, i - startPos)];
                    startPos = -1;
                }
                else
                    startPos = i;
            }
            else if (str[i] == '$')
            {
                if (startPos != -1)
                {
                    *st << var[str.substr(startPos, i - startPos)];
                    startPos = -1;
                }
                else
                    startPos = i;
            }
            else if (startPos == -1)
            {
                if (str[i] == '/' || str[i] == '\\')
                    *st << c;
                else
                    *st << str[i];
            }
        }
        std::string tmp;
        tmp = st->str();
        delete st;
        return tmp;
    }

    /**
     * @brief 执行命令的主循环
     */
    void run()
    {
        std::string c;
        while (ptr < cmd.size())
        {
            c = cmd.at(ptr).second;
            std::string val;
            switch (cmd.at(ptr).first)
            {
            case 0:
            {
                // 该命令if分支，可用
                cif(c);
                break;
            }
            case 1:
            {
                // set，可用
                int base = c.find_first_of('=');
                val = c.substr(base + 1);
                var[c.substr(0, base)] = replaceVar(val);
                break;
            }
            case 2:
            {
                // exec 可用
                system(replaceVar(c).c_str());
                break;
            }
            case 3:
            {
                // include 测试
                std::string stri = c.substr(1, c.size() - 2);
                ExecuteEntity *entity = new ExecuteEntity(config[SRC_PATH] + replaceVar(stri));
                entity->startRun();
                delete entity;
                break;
            }
            case 4:
            {
                std::string args = replaceVar(c);
                if (cmake(args))
                {
                    std::cout << "Arguement Error!" << " at line " << ptr;
                }
                break;
            }
            case 5:
            {
                std::string stri = replaceVar(c);
                readCfg(stri);
                break;
            }
            case 6:
            {
                // delFile 可用
                std::string stri = replaceVar(c);
                std::filesystem::remove(stri);
                break;
            }
            case 7:
            {
                // println 可用
                std::cout << replaceVar(c);
                std::cout << std::endl;
                break;
            }
            case 8:
            {
                // print 可用
                std::cout << replaceVar(c);
                break;
            }
            case 9:
            {
                int base = c.find_first_of('=');
                val = c.substr(base + 1);
                config["&" + c.substr(0, base)] = replaceVar(val);
            }
            }
            ptr++;
        }
    }

public:
    /**
     * @brief 构造函数
     * @param path 脚本文件路径
     */
    ExecuteEntity(std::string path)
    {
        if (path[0] == '\"')
            this->path = path.substr(1, path.size() - 2);
        else
            this->path = path;
        ptr = 0;
        fs = new std::fstream();
        fs->open(this->path, std::ios::app | std::ios::in | std::ios::out);
    }
    /**
     * @brief 析构函数
     */
    ~ExecuteEntity()
    {
        if (fs->is_open())
            fs->close();
        if (fs)
            delete fs;
        fs = nullptr;
    }
    /**
     * @brief 启动执行
     */
    void startRun()
    {
        std::string line;
        while (std::getline(*this->fs, line))
        {
            if (line[0] == '#')
                continue;
            std::pair<int, std::string> par;
            par.first = getId(line, par.second);
            cmd.push_back(par);
        }
        run();
    }
};

/*
 * 初始化SRC_PATH，即编译目录所在位置
 * 初始化RUN_ENV，即操作系统环境
 * 初始化PATH_SPLITER，即根据系统判断文件分隔符
 */
void initConfig(char *runPath)
{
    if (std::filesystem::exists("/bin"))
    {
        config[RUN_ENV] = LINUX;
        config[PATH_SPLITER] = "/";
    }
    else
    {
        config[RUN_ENV] = WINDOWS;
        config[PATH_SPLITER] = "\\";
    }
    std::string path = runPath;
    path = path.substr(path.find_last_of('/') + 1 + path.find_last_of('\\'));
    config[SRC_PATH] = path;
}

/*
 * argv需要两个参数，第一个是文件路径，第二个是makeconfig的路径
 */
int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Argvunment need two!";
        exit(0);
    }
    initConfig(argv[0]);
    ExecuteEntity *exec = new ExecuteEntity(argv[1]);
    exec->startRun();
    delete exec;
    system("pause");
}