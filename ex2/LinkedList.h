#include <stdio.h>
#include <stdlib.h>
#include <iostream>

using namespace std;

//doubly linked list

template <typename T>
struct Node
{ //structure for a list's node; it has the node's info and 2 pointers
    T info;
    Node <T> *next; //pointer to the next node
    Node <T> *prev; //pointer to the previous node
};

template <typename T>
class LinkedList
{
    public:
        Node <T> *pfirst; //pointer to the first node - start of the list
        Node <T> *plast; //pointer to the last node - end of the list


void insertEventBetween(int leftid, int rightid, T e){
  if(isEmpty()){
    cout<<"Cannot insert between, the timeline is empty. "<<endl;
    return;
  }

  Node<T>* p=pfirst;
  bool k=false;
  do{
    if(p->info.id==leftid && p->next->info.id==rightid){

        Node<T>* n=new Node<T>;
        n->info = e;

        Node<T>* nn=p->next;
        n->next=nn;
        n->prev=p;
        p->next=n;
        nn->prev=n;

        k=true;
        cout<<"The event with ID: "<<n->info.id<<", was inserted between "<<leftid<<" and "<<rightid<<"."<<endl;
        break;
    }
    p=p->next;
  }while(p!=pfirst);

  if(!k){
        cout<<"An error occured. Events: "<<leftid<<" and "<<rightid<<"are not consecutive or deosn't exist."<<endl;
    }
}

void eraseCorruptedEvent(int id){
    if(isEmpty()){
        cout<<"The vent with ID:"<<id<<"doesn't exist."<<endl;
        return;
    }

    Node<T>*p=pfirst;
    bool k=false;
    do{
        if(p->info.id==id){
            k=true;

            if(pfirst==plast){
                pfirst=plast=NULL;
            }

            else{
             p->prev->next=p->next;
             p->next->prev=p->prev;
             if(p==pfirst) pfirst=p->next;
             if(p==plast) plast=p->prev;
            }
              delete p;
              cout<<"The event with ID: "<<id<<" was successfully removed"<<endl;
              break;
        }
        p=p->next;
    }while(p!=pfirst);

    if(!k){
        cout<<"The event with ID: "<<id<<" does not exist"<<endl;
    }

}

void relocateEvent(int idToMove, int newNeighborId, bool before){
  if(isEmpty()) return;

  Node<T> *m=nullptr;
  Node<T> *n=nullptr;
  Node<T> *p=pfirst;
  do{
    if(p->info.id==idToMove) m=p;
    if(p->info.id==newNeighborId) n=p;
    p=p->next;
  }while(p!=pfirst);

  if(m==nullptr || n==nullptr || m==n){
    cout<<"Cannot relocate, one or both ids not fund."<<endl;
    return;
  }

  m->prev->next=m->next;
  m->next->prev=m->prev;

  if(m==pfirst) pfirst=m->next;
  if(m==plast) plast=m->prev;

  if(before){
    m->next=n;
    m->prev=n->prev;
    n->prev->next=m;
    n->prev=m;

    if(n==pfirst) pfirst=m;
  }
  else{
    m->prev=n;
    m->next=n->next;
    n->next->prev=m;
    n->next=m;
    if(n==plast) plast=m;
  }

  cout<<"The vent with ID: "<<idToMove<<" was successfully relocated."<<endl;

}

void displayChronology(){
    if(isEmpty()){
        cout<<"There is no events to display";
        return;
    }

    cout<<"All events displayed in the current order"<<endl;
   Node<T>*p=pfirst;
    do{
        cout<<"Event with ID: "<<p->info.id<<", description: "<<p->info.description<<", year: "<<p->info.year<<", impact "<<p->info.impact<<endl;
        p=p->next;
    }while(p!=pfirst);
    cout<<endl;
}

int computeTotalImpact(){
    if(isEmpty()){
        cout<<"The toal impact is 0, not any event occured";
        return 0;
    }

    Node<T>*p=pfirst;
    int c=0;
    do{
       c=c+p->info.impact;
       p=p->next; 
    }while(p!=pfirst);

    return c;

}

void stabilizeTimeline(int threshold){

    if(isEmpty() || pfirst==plast)return;
    Node<T>*p=pfirst;
    Node<T>*l=plast;
    bool k=false;

    while(!k){
        if(p==l)k=true;
        Node<T>*n=p->next;

    

    if(p->info.impact>=threshold && p!=pfirst){
        p->prev->next=p->next;
        p->next->prev=p->prev;

        if(p==plast)plast=p->prev;
        p->next=pfirst;
        p->prev=plast;
        pfirst->prev=p;
        plast->next=p;
        pfirst=p;
    }

    p=n;
}
  cout<<"The events with the impact >= "<<threshold<<" was moved to begining."<<endl;
}
    void printDuplicates() {
    if (isEmpty()) return;
    Node<T>* p = pfirst;
    do {
        Node<T>* q = p->next;
        int f = 0;
    
        while (q != pfirst) {
            if (p->info == q->info) {
                f = 1;
                break;
            }
            q = q->next;
        }

        if (f == 1) {
            Node<T>* c = pfirst;
            int z = 0;
            while (c != p) {
                if (c->info == p->info) {
                    z = 1;
                    break;
                }
                c = c->next;
            }
            if (z == 0) {
                cout << p->info.id << " is a duplicate." << endl;
            }
        }
        p = p->next;
    } while (p != pfirst);
}
    void addFirst(T x) {
    Node<T> *paux = new Node<T>;
    paux->info = x;

    if (pfirst == NULL) {
        pfirst = plast = paux;
        paux->next = pfirst;
        paux->prev = pfirst;
    } else {
        paux->next = pfirst;
        paux->prev = plast;
        pfirst->prev = paux;
        plast->next = paux;
        pfirst = paux;
    }
}

    void addLast(T x) {
    Node<T> *paux = new Node<T>;
    paux->info = x;

    if (pfirst == NULL) {
        pfirst = plast = paux;
        paux->next = pfirst; 
        paux->prev = pfirst; 
    } else {
        paux->prev = plast;
        paux->next = pfirst; 
        plast->next = paux;
        pfirst->prev = paux; 
        plast = paux;
    }
}

    T getInfo (Node<T>* p)
    {
		//return info from a specific node
        return p->info;
    }

    void removeFirst() {
    if (pfirst != NULL) {
        Node<T>* paux = pfirst;
        if (pfirst == plast) {
            pfirst = plast = NULL;
        } else {
            pfirst = pfirst->next;
            pfirst->prev = plast;
            plast->next = pfirst;
        }
        delete paux;
    } else {
        cout << "The list is empty" << endl;
    }
}

    void removeLast() {
    if (plast != NULL) {
        Node<T> *paux = plast;
        if (pfirst == plast) {
            pfirst = plast = NULL;
        } else {
            plast = plast->prev;
            plast->next = pfirst;
            pfirst->prev = plast;
        }
        delete paux;
    } else {
        cout << "The list is empty" << endl;
    }
}

    Node <T>* findFirstOccurrence(T x) {
    if (isEmpty()) return NULL;
    Node <T> *paux = pfirst;
    do {
        if (paux->info == x) return paux;
        paux = paux->next;
    } while (paux != pfirst);
    return NULL;
}

Node <T>* findLastOccurrence(T x) {
    if (isEmpty()) return NULL;
    Node <T> *paux = plast;
    do {
        if (paux->info == x) return paux;
        paux = paux->prev;
    } while (paux != plast);
    return NULL;
}

    void removeFirstOccurrence(T x)
    {
        //remove the first node which has the info x
        Node <T> *px;

        px = findFirstOccurrence(x); //px must be removed

        if (px != NULL)
        {//we must re-link the pointers
            if (pfirst==plast){
                pfirst=plast=NULL;}
                else{
                  px->prev->next=px->next;
                  px->next->prev=px->prev;
                  if(px==pfirst) pfirst=px->next;
                  if(px==plast) plast=px->prev;
            }
            delete px;
        }
    }

    void removeLastOccurrence(T x)
    {
        //remove the last node which has the info x
        Node <T> *px;

        px = findLastOccurrence(x);

        if (px != NULL)
        {
           if(pfirst==plast){
            pfirst=plast=NULL;
           } else {
             px->prev->next=px->next;
             px->next->prev=px->prev;
             if(px==pfirst)pfirst=px->next;
             if(px==plast)plast=px->prev;
           }
           delete px;
        }
    }

    int isEmpty()
    { //check if the list is empty
        return (pfirst == NULL);
    }

   void printList() { // One clear definition
    if (pfirst == NULL) return;
    Node<T> *p = pfirst;
    do {
        cout << p->info << " ";
        p = p->next;
    } while (p != pfirst); 
    cout << endl;
}

    LinkedList()
    { //constructor
        pfirst = plast = NULL;
    }

};

