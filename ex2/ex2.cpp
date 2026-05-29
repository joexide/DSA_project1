#include<iostream>
#include<string>
#include"LinkedList.h"
using namespace std;

struct Event{
    int id;
    string description;
    int year;
    int impact;

    bool operator==(const Event& n) const {
        return id==n.id;
    }
};

Event readEvent(){
    Event e;
    cout<<"Enter ID: "; 
    cin>>e.id;
    cout<<"Enter year: ";
    cin>>e.year;
    cout<<"Enter Impact: ";
    cin>>e.impact; 
    cout<<"Enter description: ";
    cin.ignore();
    getline(cin, e.description);
    return e;
}

void recordAncientEvent(LinkedList<Event> &t, Event e){
    t.addFirst(e);
    cout<<"The event with ID: "<<e.id<<" was successfully added to the beginning."<<endl;
}

void recordRecentEvent(LinkedList<Event> &t, Event e){
    t.addLast(e);
    cout<<"The event with ID: "<<e.id<<" was successfully added to the end."<<endl;
}

int main(){

    LinkedList<Event>t;
    int a;
    do{
        cout<<endl;
        cout<<">>> TIMELINE RECONSTRUCTION SYSTEM <<<"<<endl<<endl;
        cout<<"(1) Record Ancient Event (Add First)."<<endl;
        cout<<"(2) Record Recent Event (Add Last)."<<endl;
        cout<<"(3) Insert Event Between Two Other Events by IDs."<<endl;
        cout<<"(4) Relocate Event."<<endl;
        cout<<"(5) Erase Corupted Event."<<endl;
        cout<<"(6) Stabilize Timeline by Impact Threshold."<<endl;
        cout<<"(7) Display Chronology."<<endl;
        cout<<"(8) Compute The Total Impact."<<endl;
        cout<<"(0) Exit. "<<endl<<endl;
        cout<<"Choice: "; 
        cin>>a;
        switch (a){
            case 1: {
                recordAncientEvent(t, readEvent());
                break;
            }
            case 2: {
                recordRecentEvent(t, readEvent());
                break;
            }
            case 3: {
                int il, ir;
                cout<<"Insert ID of the left event: ";
                cin>>il;
                cout<<"Insert ID of the right event: ";
                cin>>ir;
                cout<<"Insert data for the new event: ";
                t.insertEventBetween(il, ir, readEvent());
                break;
            }
            case 4: {
                int im, n, p;
                cout<<"Inset ID of the event to move: ";
                cin>>im;
                cout<<"insert ID of the neighbot event: ";
                cin>>n;
                cout<<"Place the event before[1] or after[0] the neighbor? ";
                cin>>p;
                while(p!=0&&p!=1){ 
                    
                    cout<<"Enter en available credential: ";
                    cin>>p;
                }
                
                t.relocateEvent(im,n,(p==1));
                break;
            }
           case 5: {
            int id;
            cout<<"Insert the corruped event ID to erase: ";
            cin>>id;
            t.eraseCorruptedEvent(id);
            break;
           }
          case 6: {
            int th;
            cout<<"Insert impact threshold for the stabilization: ";
            cin>>th;
            t.stabilizeTimeline(th);
            break;
          }
          case 7: {
            t.displayChronology();
            break;
          }
          case 8: {
            cout<<"The total impact of the timeline: "<<t.computeTotalImpact()<<endl;
            break;
          }

          case 0: {
            cout<<"Exiting th system....."<<endl;
            break;
          }
          default: cout<<"Invalid choice, please try again!"<<endl;

        }
    }while(a!=0);
    return 0;
}