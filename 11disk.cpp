#include <iostream>
#include <cmath>

using namespace std;

int main() {

    int n, head;

    cout << "Enter number of requests: ";
    cin >> n;

    int req[n];

    cout << "Enter requests: ";

    for(int i = 0; i < n; i++) {
        cin >> req[i];
    }

    cout << "Enter initial head position: ";
    cin >> head;

    int totalSeek = 0;

    cout << "\nSeek Sequence: " << head;

    for(int i = 0; i < n; i++) {

        totalSeek += abs(req[i] - head);

        head = req[i];

        cout << " -> " << head;
    }

    cout << "\nTotal Seek Time = "
         << totalSeek;

    return 0;
}

#include <iostream>
#include <cmath>
#include <climits>
using namespace std;

int main(){
    int n;
    cout<<" Enter number of requests: ";
    cin>>n;

    int req[n];

    cout<<" Enter requests: ";
    for(int i=0; i<n; i++){
        cin>>req[i];
    }


    int time = 0;
    int head;
    cout<<" Enter initial head position: ";
    cin>>head;

     cout<<"\nSeek Sequence: "<<head;
    //sstf
    bool finished[n];
    for(int i=0; i<n; i++){
        finished[i] = false;
    }

    int count = 0;

    while(count<n){
        int mindist = INT_MAX;
        int next = -1;
        for(int i=0; i<n; i++){
            if(!finished[i]){
                int dist = abs(req[i] - head);
                if(dist < mindist){
                    mindist = dist;
                    next = i;
                }
            }
        }
        finished[next] = true;
        time += mindist;
        head = req[next];
        cout<<" -> "<<head;
        count++;
    }

    cout<<"\nTotal Seek Time = "<<time;
    return 0;
}

//scan 
#include <iostream>
#include <cmath>
#include <climits>
using namespace std;

int main(){
    int n;
    cout<<" Enter number of requests: ";
    cin>>n;

    int req[n];
    cout<<" Enter requests: ";
    for(int i=0; i<n; i++){
        cin>>req[i];
    }
    int time = 0;
    int head;
    cout<<" Enter initial head position: ";
    cin>>head;

    cout<<"\nSeek Sequence: "<<head;
     

    for(int i=0; i<n; i++){
        for(int j=0; j<n-1-i; j++){
            if(req[j] > req[j+1]){
                swap(req[j], req[j+1]);
            }
        }
    }

    //find head position in sorted array
    int pos = 0;
    for(int i=0; i<n; i++){
        if(req[i] >= head){
            pos = i;
            break;
        }
    }
    for(int i=pos; i<n; i++){
        time += abs(req[i] - head);
        head = req[i];
        cout<<" -> "<<head;
    }

    //go to end
    time += abs(199 - head);
    head = 199;

    for(int i=pos-1; i>=0; i--){
        time += abs(req[i] - head);
        head = req[i];
        cout<<" -> "<<head;
    }
    cout<<"\nTotal Seek Time = "<<time;
    return 0;
}
