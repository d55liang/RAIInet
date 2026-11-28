// Subject: stores a vector of observers and
//   notifies them when a change occurs
export module subject;
import <vector>;
import observer;


export class Subject {
      std::vector<Observer *> observers;
    public:
      // Destructor
      virtual ~Subject() = 0;
      // Adds o as an observer
      void attach(Observer *o);
      // Removes o as an observer
      void detach(Observer *o);
    protected:
      // Notify all observers
      void notifyObservers();
};
