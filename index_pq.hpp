 #ifndef INDEX_PRIORITY_QUEUE_HPP_
#define INDEX_PRIORITY_QUEUE_HPP_

#include <vector>
#include <algorithm>

template <typename T>
class IndexPriorityQueue {
 private:
  // vector to hold priorities.  
  // priorities.at(i) is the priority associated to index i
  // the heap will only contain indices, we look up priorities
  // in this vector as needed
  std::vector<T> priorities {};
  // priorityQueue stores indices: priorityQueue.at(i) is an index
  // priorityQueue functions as the heap and is heap ordered: 
  // priorities.at(priorityQueue.at(i)) <= priorities.at(priorityQueue.at(2 * i)) 
  // priorities.at(priorityQueue.at(i)) <= priorities.at(priorityQueue.at(2 * i) + 1) 
  std::vector<int> priorityQueue {};
  // indexToPosition.at(i) is the position in priorityQueue of index i
  // priorityQueue.at(indexToPosition.at(i)) = i
  // indexToPosition.at(priorityQueue.at(j)) = j
  std::vector<int> indexToPosition {};
  int size_ = 0;

 public:
  explicit IndexPriorityQueue(int);
  void push(const T&, int);
  void pop();
  void erase(int);
  bool contains(unsigned) const;
  void changeKey(const T&, int);
  std::pair<T, int> top() const;
  bool empty() const;
  int size() const;
  void swim(int);
  void sink(int);

 private:
  // TODO: you may want to add your own member functions. swim? sink?
  

// Useful helper functions
int leftChild(int i) {
  return 2*i;
}

int rightChild(int i) {
  return 2*i + 1;
}

int parent(int i) {
  return i/2;
}






};
template <typename T>
void IndexPriorityQueue<T>::swim(int k) {
  
  for(int p = parent(k); p > 0; p = parent(p)){
    
    if(priorities[priorityQueue[k]] > priorities[priorityQueue[p]]){
      return;
    }
    std::swap(priorityQueue[k], priorityQueue[p]);
   indexToPosition[priorityQueue[k]] = k;
   indexToPosition[priorityQueue[p]] = p;
    k = p;
  }
}

template <typename T>
void IndexPriorityQueue<T>::sink(int start){
  
  
  for(int i =start; leftChild(i) <= size_;){
    int left = leftChild(i);
    int toSwap = left;
    int right = rightChild(i);
    if(right <= size_ && priorities[priorityQueue[left]] > priorities[priorityQueue[right]]){
      toSwap = right;
    }
    if (priorities[priorityQueue[i]] < priorities[priorityQueue[toSwap]]) {
      return;
    }
    std::swap(priorityQueue[i], priorityQueue[toSwap]);
    indexToPosition[priorityQueue[i]] = i;
    indexToPosition[priorityQueue[toSwap]] = toSwap;
    i = toSwap;
  }
}

// IndexPriorityQueue member functions
template <typename T>
IndexPriorityQueue<T>::IndexPriorityQueue(int N): priorities(N), priorityQueue(N+1), indexToPosition(N, -1), size_(0) {
}

template <typename T>
bool IndexPriorityQueue<T>::empty() const {
  return size_ == 0;
}

template <typename T>
int IndexPriorityQueue<T>::size() const {
  return size_;
}

template <typename T>
void IndexPriorityQueue<T>::push(const T& priority, int index) {
  if(contains(index)){
    return;
  }
  ++size_;
  priorityQueue[size_] = index;
  priorities[index] = priority;
  indexToPosition[index] = size_;
  
  swim(size_);
}

template <typename T>
void IndexPriorityQueue<T>::pop() {
  if (size_ == 0){
    return;
  }
int root = priorityQueue[1];
int leaf = priorityQueue[size_];
priorityQueue[1] = leaf;
//indexToPosition[priorityQueue[1]] = 1;
indexToPosition[root] = -1;
size_--;
sink(1);
}

template <typename T>
void IndexPriorityQueue<T>::erase(int index) {
    
  int position = indexToPosition[index];
  if(position == -1){
   return;
  }
  std::swap(priorityQueue[position], priorityQueue[size_]);
  indexToPosition[priorityQueue[position]] = position;
  indexToPosition[index] = -1;
  --size_;
  unsigned current = priorityQueue[position];
  unsigned p = priorityQueue[parent(position)];
  if(position == 1){
    sink(position);
    return;
  }
  
  if(priorities[current] < priorities[p]){
    swim(position);
} else{
    sink(position);
  }
  
}

template <typename T>
std::pair<T, int> IndexPriorityQueue<T>::top() const {
  int topIndex = priorityQueue[1];
   return {priorities[topIndex], topIndex};
}

// if vertex i is not present, insert it with key
// otherwise change the associated key value of i to key
template <typename T>
void IndexPriorityQueue<T>::changeKey(const T& key, int index) {
  if(indexToPosition[index] == -1){
    push(key, index);
    return;
  }
  if(key < priorities[index]){
    int position = indexToPosition[index];
    priorities[index] = key;
    swim(position);
   // sink(1);
  } else if (key > priorities[index]){
      int position = indexToPosition[index];
    priorities[index] = key;
    //swim(position);
    sink(position);
  }
}

template <typename T>
bool IndexPriorityQueue<T>::contains(unsigned index) const {
  if(index >= priorities.size()){
    return false;
  }
  return indexToPosition[index] != -1;
}


#endif      // INDEX_PRIORITY_QUEUE_HPP_
