#include <iostream>
#include <string>
#include <vector>

std::string extract_col(
    const std::vector<std::string>& grid,
    int col
){
    int collen = grid.size();
    std::string cols = "";

    for(int i = 0; i < collen; i++){
        cols += grid[i][col];
    }
    return cols;
}

int match_line(
    const std::string& line,
    const std::string& word
){
    int linelen = line.length();
    int wordlen = word.length();
    int start_index = -1;
    int index = 0;

    while(index + wordlen <= linelen && start_index == -1){
        if(line.substr(index, wordlen) == word){
            start_index = index;
        }
        index++;
    }
    return start_index;
}

void replace_hor(
    std::vector<std::string>& solution,
    const std::string& word,
    int row,
    int start_index
){
    for(int i = 0; i < word.length(); i++){
        solution[row][start_index + i] = word[i];
    }
}

void replace_ver(
    std::vector<std::string>& solution,
    const std::string& word,
    int col,
    int start_index
){
    for(int i = 0; i < word.length(); i++){
        solution[start_index + i][col] = word[i];
    }
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    int rowlen = grid[0].size();
    int collen = grid.size();
    std::vector<std::string> columns;

    for(int v = 0; v < rowlen; v++){
        columns.push_back(extract_col(grid, v));
    }

    for(int i = 0; i < collen; i++){
        solution.push_back(std::string(rowlen, '#'));
    }

    for(int j = 0; j < words.size(); j++){
        bool found = false;

        for(int r = 0; r < collen && found == false; r++){
            int start_index = match_line(grid[r], words[j]);

            if(start_index != -1){
                replace_hor(solution, words[j], r, start_index);
                found = true;
            }
        }

        for(int c = 0; c < rowlen && found == false; c++){
            int start_index = match_line(columns[c], words[j]);

            if(start_index != -1){
                replace_ver(solution, words[j], c, start_index);
                found = true;
            }
        }

        if(!found){
            not_found.push_back(words[j]);
        }
    }
}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}