#include <iostream>
#include <vector>
#include<string>
#include<tuple>



bool row_check(const std::vector<std::string>& grid, const std::vector<std::string>& words,int frow, int fcol, int word_ind){
    std::string target;
    target= words[word_ind];
    if(fcol+target.size()>grid[frow].size()){
        return false;
    }
    for(int i=0;i<target.size();i++){
        if(target[i]!= grid[frow][fcol + i]){
            return false;
        }
    }
    return true;
    
}

bool col_check(const std::vector<std::string>& grid, const std::vector<std::string>& words,int frow, int fcol, int word_ind){
    std::string target;
    target= words[word_ind];
    if(frow+target.size()>grid.size()){
        return false;
    }
    for(int i=0;i<target.size();i++){
        if(target[i]!= grid[frow+i][fcol]){
            return false;
        }
    }  
    return true;
}


std::tuple<int,std::string,int,int> fletter_finder(const std::vector<std::string>& grid, const std::vector<std::string>& words,int word_ind){
    char fletter;
    fletter=words[word_ind][0];
    for(int j=0;j<grid.size();j++){
        std::string line;
        line=grid[j];
        for(int k=0;k<line.size();k++){
            char let;
            let = line[k];
            if(fletter == let){
                if(row_check(grid,words,j,k,word_ind)||col_check(grid,words,j,k,word_ind)== true){
                    if(row_check(grid,words,j,k,word_ind)==true){
                        return {word_ind,"row",j,k};
                    }
                    if(col_check(grid,words,j,k,word_ind)== true){
                        return{word_ind,"column",j,k};
                    }
                }
            }
        }
    }
    return {-1,"neither",-1,-1};
}








void find_words(const std::vector<std::string>& grid, const std::vector<std::string>& words,std::vector<std::string>& solution,std::vector<std::string>& not_found){
    solution.clear();
    not_found.clear();
    for(int i=0;i<grid.size();i++){
        solution.push_back(std::string(grid[i].size(),'#'));
    }


    for(int a=0;a<words.size();a++){
        auto[ind,direction,row,col]=fletter_finder(grid,words,a);
        if(ind!= -1){
            if(direction=="row"){
                for(int x=0;x<words[a].size();x++){
                    solution[row][col+x]=(words[a][x]);
                }
            }
            if(direction=="column"){
                for(int y=0; y<words[a].size();y++){
                    solution[row+y][col]=words[a][y];
                }
            }

            
        }
        else{
           not_found.push_back(words[a]);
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