// CoreServer - the server at the end of the path that the player protects
#ifndef CORESERVER_HPP
#define CORESERVER_HPP

// attacks travel along the cables towards the company's core server.
// responsible for representing the server, keeping server integrity
// initially the server integrity is 100%, and it goes down with every attack that reaches it.

class CoreServer {
    private:
        int integrity;   // 100 at the start, 0 means the data is breached

    public:
        CoreServer();   // starts at full integrity
        void takeHit(int damage);  // damage is how much integrity a particular attack causes.
        bool isBreached() const; // only checks the integrity so const in order to make sure nothing gets changed.
        int getIntegrity() const; //only to return the integrity so const in order to make sure nothing gets changed.
};

#endif