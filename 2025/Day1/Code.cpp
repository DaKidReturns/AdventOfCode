#include<iostream>
#include<fstream>
#include<vector>
#include<string>

constexpr int INITIAL_COUNT = 50;
 

int processRotationPart1(char dir, int degree )
{

    static int part1Password = 0;
    static int count = INITIAL_COUNT;
    bool moveFlag = false;
    
    if(degree > 100){
        degree = degree %100;
    }
    int rot = degree;
    if (dir == 'L')
        rot = -degree;
    int oldCount = count;
    count += rot;

    if(count > 99)
    {
        count -=100;
    }
    if (count < 0)
    {
        count += 100;
    }

    if (count == 0 && moveFlag == false)
    {
        part1Password += 1;
        // std::cout << "At 0"<<std::endl;
    }
    return part1Password;

}
int processRotationPart2(char dir, int degree )
{
    bool moveFlag = false;
    static int part2Password = 0;
    static int count = INITIAL_COUNT;
    
    if(degree > 100){
        part2Password += (degree / 100);
        degree = degree %100;
    }
    int rot = degree;
    if (dir == 'L')
        rot = -degree;
    // std::cout<< "Roating "<<dir <<degree<<" from "<< count << " "<<std::endl;
    int oldCount = count;
    count += rot;

    if(oldCount >0 && count <0)
    {
        moveFlag = true;
        part2Password +=1;
        // std::cout << "Passed 0 going left"<<std::endl;
    }
    else if(oldCount <= 99 and count > 99)
    {
        moveFlag = true;
        part2Password +=1;
        // std::cout << "Passed 0 going right"<<std::endl;
    }

    if(count > 99)
    {
        count -=100;
    }
    if (count < 0)
    {
        count += 100;
    }

    if (count == 0 && moveFlag == false)
    {
        part2Password += 1;
        // std::cout << "At 0"<<std::endl;
    }
    return part2Password;
 
}
 
int main(){
    std::ifstream file("input1.txt");
    if(!file.is_open())
    {
        std::cerr << "Error opeinign file"<<std::endl;
        return 1;
    }
    std::string line;
    int part1Ans = 0;
    int part2Ans =0;
    while(std::getline(file, line))
    {
        int degree = std::stoi(&line.c_str()[1]);
        part1Ans = processRotationPart1(line[0],degree);
        part2Ans = processRotationPart2(line[0],degree);
    }
    file.close();
    
    std::cout << "Part1 Password is : " << part1Ans<< std::endl;
    std::cout << "Part2 Password is : " << part2Ans<< std::endl;
 
    return 0;
}