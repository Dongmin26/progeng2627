#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <vector>

int main(int argc, char* argv[]){

    if(argc != 2){
        return EXIT_FAILURE;
    }

    std::vector<std::string> v;
    std::ifstream input;
    input.open(argv[1]);

    if(!input.is_open()){
        return EXIT_FAILURE;
    }

    std::string tmp;
    while(input >> tmp){
        v.push_back(tmp);
    }

    input.close();

    for(int i = 0; i <= v.size() -1  ; i++){
        std::cout << v[i] << std::endl;
    }
}