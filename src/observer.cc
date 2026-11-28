// Observer: a display, or anything that redraws
//   when game state changes
export module observer;


export class Observer {
    public:
      // Notify method a subject calls
      virtual void notify() = 0;
      // Destructor
      virtual ~Observer() = default;
};
