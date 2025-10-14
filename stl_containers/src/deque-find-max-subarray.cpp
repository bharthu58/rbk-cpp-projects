#include <iostream>
#include <deque> 
using namespace std;
#include <vector>

void printQ(const deque<int> &mq)
{
    for(auto q : mq)
    {
        cout << q << " ";
    }
    cout << endl;
}

void printKMax(int arr[], int n, int k){
	// Handle edge cases
    if (n == 0 || k <= 0 || k>n) {
        return; 
    }
    // We'll use a sliding window approach.
    // Process the first window
    deque<int> dq;
    for (int i = 0; i < k; ++i) {
        while (!dq.empty() && arr[dq.back()] <= arr[i]) {
            dq.pop_back();
        }
        dq.push_back(i);
    }
    
     // Slide the window
    for (int i = k; i < n; ++i) {
        cout << arr[dq.front()] << " "; // The element at the front is the largest of the last window
        // Remove elements out of the current window
        if (!dq.empty() && dq.front() <= i - k) {
            dq.pop_front();
        }

        // Remove smaller elements from the back
        while (!dq.empty() && arr[dq.back()] <= arr[i]) {
            dq.pop_back();
        }
        dq.push_back(i);
    }
    cout << arr[dq.front()] << endl; // Largest element of the last window

    /*
    // brute force method - large complexity.
    for(int i=0; i<n-1; i++)
    {
        if(i+k > n)
            break;
        int knum = k;
        int max = 0;
        while(knum >0)
        {
            if(arr[i+knum-1] > max)
                max = arr[i+knum-1];
            --knum;
        }
        cout << max << " ";
    }
    cout << endl;
*/
    
}

int main(){
 
	int t;
	cin >> t;
	while(t>0) {
		int n,k;
    	cin >> n >> k;
    	int i;
    	int arr[n];
    	for(i=0;i<n;i++)
      		cin >> arr[i];
    	cout << "Max of each subarray of size " << k << " is : \n";
        printKMax(arr, n, k);
    	t--;
  	}
  	return 0;
}