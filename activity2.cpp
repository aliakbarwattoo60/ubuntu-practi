#include <iostream>
#include <pthread.h>
#include <unistd.h>

using namespace std;

#define NUM_THREADS 5

// Ye function har thread chalaye ga
void *wait(void *t) {
   long tid = (long)t;
   sleep(1); // 1 second ka intezar
   cout << "Sleeping in thread " << tid << endl;
   cout << "Thread with id : " << tid << " ...exiting " << endl;
   pthread_exit(NULL);
}

int main () {
   pthread_t threads[NUM_THREADS];
   int rc;
   
   // Threads banane ka loop
   for(int i = 0; i < NUM_THREADS; i++ ) {
      cout << "main() : creating thread, " << i << endl;
      rc = pthread_create(&threads[i], NULL, wait, (void *)i);
      
      if (rc) {
         cout << "Error: unable to create thread," << rc << endl;
         return -1;
      }
   }

   // Threads ke khatam hone ka intezar karne ka loop
   for(int i = 0; i < NUM_THREADS; i++ ) {
      pthread_join(threads[i], NULL);
      cout << "Main: completed thread id :" << i << endl;
   }

   cout << "Main: program exiting." << endl;
   return 0;
}