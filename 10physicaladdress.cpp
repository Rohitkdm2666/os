#include <iostream>
#include <vector>

using namespace std;

int main() {

    int pagesize, n;
    cout << "Enter page size: ";
    cin >> pagesize;
    cout << "Enter number of pages: ";
    cin >> n;

    int pagetable[n];

    cout<<" Enter page table: ";
    for(int i=0; i<n; i++){
        cin>>pagetable[i];
    }

    int logicaladdress;
    cout<<" Enter logical address: ";
    cin>>logicaladdress;

    int pageNumber = logicaladdress / pagesize;
    int offset = logicaladdress % pagesize;

    if(pageNumber >= n){
        cout<<" Invalid logical address!\n";
        return 0;
    }

    int frameNumber = pagetable[pageNumber];
    int physicalAddress = frameNumber * pagesize + offset;

    cout<<" Physical address: "<<physicalAddress<<"\n";
    return 0;
}

#include <iostream>
using namespace std;

int main(){
    int n;
    int segsize;


    cout<<" Enter number of segments: ";
    cin>>n;

    int base[n], limit[n];

    cout<<" Enter base and limit for each segment:\n";
    for(int i=0; i<n; i++){
        cout<<" Segment "<<i<<": ";
        cin>>base[i]>>limit[i];
    }

    // cout<<" Enter logical address (segment:offset): ";
    int seg, offset;
    cout<<"Enter segno and offset: ";
    cin>>seg>>offset;

    if(seg >= n || offset >= limit[seg]){
        cout<<" Invalid logical address!\n";
        return 0;
    }

    int physicalAddress = base[seg] + offset;
    cout<<" Physical address: "<<physicalAddress<<"\n";
    return 0;
}