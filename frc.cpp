#include <iostream>
#include <fstream>
#include <string>


int main( int argc , char*argv[]){
    if(argc== 2){
        std::ifstream infile;
        infile.open(argv[1]);
        std::string word;
        while(infile>> word){
            std::cout<<word<<std::endl;
        }
        infile.close();
    }
    else{
        std::cout<<"error"<<std::endl;
    }
}