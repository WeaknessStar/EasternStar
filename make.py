import sys
import os

if __name__=="__main__":
    compilerPath=None
    if len(sys.argv) ==1:
        compilerPath = input("请输入编译器路径：")
    else:
        compilerPath = sys.argv[1]
    if os.name=="nt":
        os.execl(compilerPath,("-Os","/make/main.cpp","-o","make.exe"))
        os.execl("./make.exe",("./makeconfig"))
        os.remove("./make.exe")
    elif os.name=="posix":
        os.execl(compilerPath,("-Os","/make/main.cpp","-o","make"))
        os.execl("./make",("./makeconfig"))
        os.remove("./make")