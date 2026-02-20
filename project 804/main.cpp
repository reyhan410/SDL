#include <iostream>
using namespace std;

int main()
{
    int n;
    cin>>n;

int a[41];
    a[1]=0;
    a[2]=6;
    a[3]=6;

    for(int i=4;i<=n;i++)
        {
        a[i] = (2*a[i-1]) + (2*a[i-2]);
        }

    cout<<a[n]<<endl;



    return 0;
}