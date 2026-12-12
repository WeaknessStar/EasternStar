import sys
import os

if __name__=="__main__":
    compilerPath=None
    if len(sys.argv) ==1:
        compilerPath = input("请输入编译器路径：")
    else:
        compilerPath = sys.argv[1]
    if os.name=="nt":
        if compilerPath[compilerPath.rfind("\\")+1:]!="cl.exe":
            os.execl(compilerPath," ./make/main.cpp /EHsc /link /out:make.exe /std:c++23")
            os.execl("./make.exe","./makeconfig")
            os.remove("./make.exe")
        else:
            os.execl(compilerPath," ./make/main.cpp -o make.exe -std=c++23")
            os.execl("./make.exe",("./makeconfig"))
            os.remove("./make.exe")
    elif os.name=="posix":
        os.execl(compilerPath," ./make/main.cpp -o make -std=c++23")
        os.execl("./make",("./makeconfig"))
        os.remove("./make")