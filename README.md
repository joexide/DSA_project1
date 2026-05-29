>Exercise 1: Interactive Task Flow Manager<

<<Application overview: >>

An c++ application designed to manage the workflow of tasks by using a doubly circular linked list from a pervious labortaoty. The system ensures unique task indentification, real-time processing of the information and undo operations.

<<Data Structures used: >>

 * Structure: Task(id, description, priority components)

 * Storage: two Queue<Task>(foar waiting and history)

 * The logic: FIFO(first in, first out): tasks are processed in the order they were inserted, to implement the undo function it was it's used a fully rotation algorytm(re-enqueueing) to extract the last element and to relocate it into the waiting queue.

<<Key Features: >>
* Unique IDs: automatic incremeanting of ids in order to prevent duplicates

* Batch procesing: Function to process k tasks simultaneously.

* Input validation: The priority of every task is restricted to the interval 1-5.

* Real-time tracking of the tasks and quick lookup by id.

* Using an temporary queue to ensure correct functionality of the functions.

<<Compilation>>

* Make sure you are located in: \Postolache_Iosif-Elias_HW1\ex1

* Run the following command in the terminal:g++ ex1.cpp -o ex1 ./ex1


>Excercise 2: Timeline Reconstruction System <
 
 <<Application  overview: >>

 An c++ application  designed to manage historical events using a doubly circular linked list, enabling the user to fix chronological anomalies in a simulated timeline.

 <<Data Structures used: >>

  * ID: unique identifier for the events. 

  * Description for each event.

  * Year of the each event.

  * Impact denoted by numerical value which represent the event's significance.

  * Storage: A doubly linked list where each node points to the next and previous one, the last node links back to the first.

  * Logic: The doublly linked list allows insertion between specific ids and relocation of certain nodes, stabilization which enusres moving events to the start of the timeline.
   
<<Key Features>>
 * Move an event by id to a new position, while maintaining the circular pointers.

 * Automatically filters events based on an threshold, moving events to the beginning section of the list.

 * A function which handles pointer re-linking to ensure the circular structure.

 * A alghoritm that sums the significance of all events in the current timeline.

 
>> The functions recordRecentEvent, eraseCoruptedEvent, relocateEvent, displayChronology, computeTotalImpact and stabilizeTimeline are located in the LinkedList.h. Since LinkedList<T> is generic, the compilar needs the source code to generate the specific event, during compilation, avoiding terminal errors.

<<Compilation>>

 * useful terminal commands to know:
  *cd name_folder to have acces to a subfolder
  *cd.. to get back in the main folder
  *cd ex_number/subfoldername to get directlt into a subfolder 
 
 * Make sure you are located in \Postolache_Iosif-Elias_HW1\ex2
 * Run the following command in the terminal:
g++ ex2.cpp -o ex2
./ex2

