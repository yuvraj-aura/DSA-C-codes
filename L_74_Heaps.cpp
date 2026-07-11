#include <iostream>
#include <queue>
using namespace std;
class heap{
    public: 
        int arr[100];
        int size;
    
    heap(){
        arr[0] = -1;
        size = 0;
    }    
    void insert(int value){
        size += 1;
        int index = size;
        arr[index] = value;

        while (index > 1){
            int parent = index/2;
            if (arr[parent] < arr[index]){
                swap(arr[parent], arr[index]);
                index = parent;
            }
            else{
                return;
            }
        }
    }
    
    void print(){
        for (int i = 1; i <=size; i++){
            cout << arr[i] << ", ";
        }cout << endl;
    }
    
    void deletes(){
        if (size == 0){
            cout << "Nothing to delete" << endl;
            return;
        }
        // Step1: put last element in root node
        arr[1] = arr[size];
        // Step2: remove last element
        size--;
        // Step3: propagate root node to its correct position
        int i = 1;
        while (i < size){
            int leftIndex = 2*i;
            int rightIndex = 2*i+1;
            
            if (leftIndex < size && arr[i] < arr[leftIndex]){
                swap(arr[i], arr[leftIndex]);
                i = leftIndex;
            }
            else if (rightIndex < size && arr[i] < arr[rightIndex]){
                swap(arr[i], arr[rightIndex]);
                i = rightIndex;
            }
            else{
                return;
            }
        }
    }
};

void print(int arr[], int size){
    for (int i = 1; i <=size; i++){
        cout << arr[i] << ", ";
    }cout << endl;
}
void heapify(int arr[], int size, int index){
    int largest = index;
    int left = 2*index;
    int right = 2*index + 1;
    if (left <= size && arr[largest] < arr[left]){
        largest = left;
    }
    if (right <= size &&  arr[largest] < arr[right]){
        largest = right;
    }
    
    if (largest != index){
        swap(arr[largest], arr[index]);
        heapify(arr, size, largest);
    }
}
void heapify_MIN_HEAP(int arr[], int size, int index){
    int smallest = index;
    int left = 2*index;
    int right = 2*index + 1;
    if (left <= size && arr[smallest] > arr[left]){
        smallest = left;
    }
    else if (right <= size &&  arr[smallest] > arr[right]){
        smallest = right;
    }
    
    if (smallest != index){
        swap(arr[smallest], arr[index]);
        heapify(arr, size, smallest);
    }
}

void heapSort(int arr[], int size){
    while(size > 1){
        // step1: swap root nod with lastone
        swap(arr[size], arr[1]);
        size--;
        // step2
        heapify(arr, size, 1);
    }
}
int main() {
    heap h;
    h.insert(50);
    h.insert(55);
    h.insert(53);
    h.insert(52);
    h.insert(54);
    h.print();
    h.deletes();
    h.print();
    
    int size = 5;
    int arr[6] = {-1, 54, 53, 55, 52, 50}; 
    for (int i = size/2; i > 0; i--){
        heapify(arr, size, i);
    }
    
    cout << "Printing the array after calling heapify fn: " << endl;
    print(arr, size);
    
    cout << "Printing array after heap sort: " << endl;
    heapSort(arr, size);
    print(arr, size);

    //idea: Buidling heap using priority queue
    priority_queue<int> pq; // max-heap
    pq.push(5);
    pq.push(2);
    pq.push(8);
    cout << "Top element is: " << pq.top() << endl;
    cout << "Size is: " << pq.size();
    cout << pq.empty() << endl;

    // min heap using pq
    priority_queue<int, vector<int>, greater<int> > minheap;
    minheap.push(5);
    minheap.push(2);
    minheap.push(8);
    cout << "Top element is: " << minheap.top() << endl;
    cout << "Size is: " << minheap.size();
    cout << endl << "Is heap empty: " << minheap.empty() << endl;

    return 0;
}