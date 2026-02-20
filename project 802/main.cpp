#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    int d;
    int sum=0;
    int num=0;
    cin>>d;

d = abs(d);

while ((sum < d)||((sum-d)%2 != 0)){num += 1; sum += num;}

cout<<num<<endl;



    return 0;
}