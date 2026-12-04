#include <iostream>
#include <vector>
using namespace std;
int main (){


    int n;
    long long cmp=0,shift=0;
     cout<<"enter the number of elements";
     cin>>n;
    vector<int> a(n);
cout<<"enter the elements";
    for(int i=0;i<n;i++){
        cin>>a[i];
    }

    for(int i=1;i<n;i++){
        int j=i-1;
        int key=a[i];
        while(j>=0){

            cmp++;
            if(a[j]>key ){
                a[j+1]=a[j];
                shift++;
                j--;

            }else{
                break;
            }
            

        }
         a[j + 1] = key;
    }
    
    cout << "Sorted array: ";
    for (int x : a) cout << x << " ";

    cout<<"total comparisions\n";

    cout<<cmp;

    cout<<"Total shift\n";
    cout<<shift;



}
