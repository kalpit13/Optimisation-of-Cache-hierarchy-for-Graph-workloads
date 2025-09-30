#include<iostream>
#include"priority_queue.cpp"

int main() {
	//Used to set queue size:
	int queue_size;
	
	//flags for demo
	char continue_flag;
	bool valid_choice = false;
	char choice;
	time_t start, end;
	
	std::cout << "Welcome to a C++ Heap (Priority Queue Representation) Implementation Demo!\n";
	queue_size = 1e7 + 100;
	//initialize binary search tree structure
	PriorityQueue queue(queue_size);

	start = clock();
	for(int i=1e7; i>0; i--){
		queue.enqueue(i);
	}
	end = clock();
	std::cout << "Time to create (enqueue): " << (end - start) / (double)(CLOCKS_PER_SEC / 1000) << " ms\n"; 
	
	start = clock();
	for(int i=1e7; i>0; i--){
		queue.dequeue();
	}
	end = clock();
	std::cout << "Time to dequeue: " << (end - start) / (double)(CLOCKS_PER_SEC / 1000) << " ms\n";
}
