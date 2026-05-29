#include <iostream>
#include <string>
#include "Source_Queue.h"
#include <cstdlib>
using namespace std;

struct Task{
  int id;
  string description;
  int priority;

  bool operator==(const Task& q) const{
    return id==q.id;
  }
};

void addaNewTask(Queue<Task> &q, int &c, int &wt){
  Task nt;
  nt.id=c;

  cout<<"Insert the description: ";
  getline(cin>> ws, nt.description);
  
  int pr;
  do{ cout<<"Insert the priority, must be between 1 and 5; ";
      cin>>pr;
  if(pr<1||pr>5){
    cout<<"An error occureed. The priority must be between 1 and 5, please try again a vaild priority!"<<endl;
  }
 }while(pr<1||pr>5);

 nt.priority=pr;
 q.enqueue(nt);

 cout<<"Your task with the ID "<<nt.id<<" was added successfully."<<endl;
 wt++;
 c++;
}

void processtheNextTask(Queue<Task> &q, Queue<Task> &ql, int &pt, int &wt){
  if(ql.isEmpty()){
    cout<<"An error occurred. There are not tasks to process!"<<endl;
    return;
  }

  Task t=ql.dequeue();
  cout<<"The task which is processing: "<<"ID: "<<t.id<<" ,description: "<<t.description<<endl;
  q.enqueue(t);


  cout<<"The task was successfully processed! "<<endl;
  pt++;
  wt--;
}

void undotheLastProcessedTask(Queue<Task> &q, Queue<Task> &ql, int &ut, int &pt, int &wt){
  if(q.isEmpty()){
    cout<<"An error occurred, there is not any task processed to undo!"<<endl;
    return;
  }
  Queue<Task> i;
  Task t;

   while(!q.isEmpty()){
    t=q.dequeue();
    if(!q.isEmpty()){
      i.enqueue(t);
    }
   }

   while(!i.isEmpty()){
    q.enqueue(i.dequeue());
   }
   
    ql.enqueue(t);
  cout<<"Undo of the task: "<<t.description<<" succeded!"<<endl;
  ut++;
  wt++;
  pt--;
}

void displayallWaitingTasks(Queue<Task> &ql){
  if(ql.isEmpty()){
    cout<<"No waiting tasks"<<endl;
    return;
  }
   
  Queue<Task> m;
  cout<<"All waiting list tasks displayed properly:"<<endl;
  
  while(!ql.isEmpty()){
    Task t=ql.dequeue();
    cout<<"ID: "<<t.id<<", priority: "<<t.priority<< ", description: "<<t.description<<endl<<endl;
    m.enqueue(t);
  }

  while(!m.isEmpty()){
    ql.enqueue(m.dequeue());
  }
  cout<<endl;
}

void displayProcessedTaskHistory(Queue<Task> &q){
  if(q.isEmpty()){
    cout<<"No processed tasks."<<endl;
    return;
  }
  
  Queue<Task> m;
  cout<<"All procesed tasks from history, starting with the most recent one: "<<endl;
  
  while(!q.isEmpty()){
    Task t=q.dequeue();
    cout<<"ID: "<<t.id<<", priority:"<<t.priority<<",description: "<<t.description<<endl;
    m.enqueue(t);
  }

  while(!m.isEmpty()){
    q.enqueue(m.dequeue());
  }

  cout<<endl;
}

void processNextkTasks(int k, Queue<Task> &q, Queue<Task> &ql, int &wt, int &pt){
   if(ql.isEmpty()) {
    cout<<"There is not any waiting tasks to process."<<endl;
    return;}
    int ok=0;
    while(ok<k && !ql.isEmpty()){
      Task t=ql.dequeue();
      cout<<"Processing "<<(ok+1)<<", ID: "<<t.id<<", description: "<<t.description<<endl;
      q.enqueue(t);
      ok++;
      pt++;
      wt--;
    }
    if(ok<k){
      cout<<"Only "<<ok<<" tasks could be processed."<<endl;
    }else{
      cout<<"All "<<k<< " tasks were processed."<<endl;
    }
   }


void searchforaTaskById(int id, Queue<Task> &q, Queue<Task> &ql){
  bool d=false;
  Queue<Task> m;

  while(!ql.isEmpty()){
    Task t=ql.dequeue();
      if(t.id==id && !d){
        cout<<"Task found in the waiting list, with ID: "<<t.id<<", priority: "<<t.priority<<", description: "<<t.description<<endl;
        d=true;
      
    }
    m.enqueue(t);
  }

  while(!m.isEmpty()){
    ql.enqueue(m.dequeue());
  }

  if(d) return;

  while(!q.isEmpty()){ 
    Task t=q.dequeue();
      if(t.id==id){
        cout<<"Task found in the processed list, with ID: "<<t.id<<", priority: "<<t.priority<<", description: "<<t.description<<endl;
        d=true;
      }
      m.enqueue(t);
    }
     
    while(!m.isEmpty()){
      q.enqueue(m.dequeue());
    }

    if(!d)cout<<"Task not found";


  }

  


void displayStatistics(int &wt, int &pt, int &ut ){
  cout<<"-- Statistics --"<<endl<<endl;
  cout<<"Total number of waiting tasks: "<< wt<<endl;
  cout<<"Total number of processed tasks: "<<pt<<endl;
  cout<<"Total number of successful undo operations: "<<ut<<endl;
  cout<<"__________"<<endl;
}

void Exit(){
  cout<<"The program is terminating..."<<endl;
  exit(0);
}

int main(){
Queue<Task> ql,q;
int id=1, wt=0, pt=0, ut=0,a;
bool d=true;
cout<<endl;
cout<<"~~~ Welcome to your Interactive Task Flow Manager ~~~"<<endl;
while(d){
  cout<<endl<<"<<<< Menu of commands >>>>"<<endl;
  cout<<endl;
  cout<<"[1] Add new task. "<<endl;
  cout<<"[2] Process next task."<<endl;
  cout<<"[3] Undo last processed task."<<endl;
  cout<<"[4] Display waiting tasks."<<endl;
  cout<<"[5] Display processed task from history."<<endl;
  cout<<"[6] Proces next k tasks."<<endl;
  cout<<"[7] Search task by ID."<<endl;
  cout<<"[8] Display statistics."<<endl;
  cout<<"[9] Exit."<<endl;
  cout<<endl;

  cin>>a;

  switch(a){

    case 1: 
       addaNewTask(ql, id, wt);
       break;
    case 2:
       processtheNextTask(q, ql, pt, wt);
       break;
    case 3:
       undotheLastProcessedTask(q, ql, ut, pt, wt);
       break;
    case 4:
       displayallWaitingTasks(ql);
       break;
    case 5:
       displayProcessedTaskHistory(q);
       break;
    case 6:{
      int k;
      cout<<"Insert the number of tasks you want to process: ";
      cin>>k;
      processNextkTasks(k, q, ql, wt, pt);
      break;}
    case 7:{
      int tid;
      cout<<"Insert task ID you want to search: ";
      cin>>tid;
      searchforaTaskById(tid, ql, q);
      break;}
    case 8:
       displayStatistics(wt,pt,ut);
       break;
    case 9:{
       Exit();
       break;}
    default:
       cout<<"Your option is invalid, try an available one between 1 and 9.";
       break;
       


  }
}

return 0;
}