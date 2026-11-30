#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <sstream>
#include <string>

std::vector<double> line_tovector(std::string ourline){  // takes our line and using ss stream, takes each piece of ths string and puts it into a vector.
    std::stringstream ss;
    std::string tmp;
    std::vector<double> out;
    ss<<ourline;
    while(ss>>tmp){
        out.push_back(std::stod(tmp));
    }

    return out;


}


std::vector<std::vector<double>> get_vector(std::string file_n){ 
    std::ifstream infile; 
    infile.open(file_n);// open file
    std::string line; 
    std::vector<std::vector<double>> matr; //creates a vector of vectors type double
    while(std::getline(infile,line)){ //gets a line from infile, and stores it in the variable line.
        matr.push_back(line_tovector(line)); // uses the line to vector function to store our line in the matrix
    }
    return matr;
}

std::vector<std::vector<double>> mat_mult(std::vector<std::vector<double>> m1, std::vector<std::vector<double>> m2){
    std::vector<std::vector<double>> mout;
    for(int i=0;i<m1.size();i++){ 
        std::vector<double> s_line=m1[i];
        std::vector<double> row; // gets each row of matrix 1
        for(int j=0;j<m1.size();j++){
            double sum=0;
            for(int b=0;b<m2.size();b++){
                double m2n=m2[b][j];// gets each member of that indexed column of matrix 2
                double val;
                val=m1[i][b] * m2n;
                sum += val;
            }
            row.push_back(sum);
        }
        mout.push_back(row);

    }
    return mout;
}

int main(int argc, char* argv[]){
    if(argc!=3){
        return EXIT_FAILURE;
    }
    else{
        std::string f1 =argv[1];
        std::string f2 =argv[2];

        std::vector<std::vector<double>> mat1=get_vector(f1);
        std::vector<std::vector<double>> mat2=get_vector(f2);

        std::vector<std::vector<double>> product;
        product=mat_mult(mat1,mat2);
        for(int k=0;k<product.size();k++){
            std::vector<double> prow=product[k];
            for(int a=0;a<product[k].size();a++){
                double value=prow[a];
                std::cout<< value<< " " ;
            }
            std::cout<< std::endl;
        }
       
    }
       

}