#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>
#include <stack>
#include <queue>
#include <functional>
using namespace std;

enum TravelClass { BUSINESS, ECONOMY };
struct passenger {
    string passport;
    string seatnumber;
    string name;
    TravelClass travelClass = ECONOMY;   
    bool hasBooking = false;
    bool checkedIn = false;
};
struct WaitlistNode {
    string passport;
    WaitlistNode* next = nullptr;
    WaitlistNode* prev = nullptr;

    WaitlistNode(const string& p) {
        passport = p;
    }
};

// ---------- boarding queue (priority queue) ----------
struct BoardEntry {
    passenger p;
    int arrival;
};
struct BoardCompare {
    bool operator()(const BoardEntry& a, const BoardEntry& b) const {
        if (a.p.travelClass != b.p.travelClass)
            return a.p.travelClass == ECONOMY;
        return a.arrival > b.arrival;
    }
};
priority_queue<BoardEntry, vector<BoardEntry>, BoardCompare> boardingPQ;
int arrivalCounter = 0;

// ---------- stacks ----------
stack<BoardEntry> boardedStack;
stack<string> luggageStack;

// ---------- landing queue (linked list) ----------
struct LandNode {
    string flight;
    LandNode* next;
};
LandNode* landHead = NULL;
LandNode* landTail = NULL;

// ---------- luggage ----------
void loadLuggage(string passport) {
    luggageStack.push(passport);
    cout << "Luggage of passenger " << passport << " loaded." << endl;
}
void unloadLuggage() {
    if (luggageStack.empty()) {
        cout << "No luggage to unload." << endl;
        return;
    }
    cout << "Luggage of passenger " << luggageStack.top() << " unloaded." << endl;
    luggageStack.pop();
}

// ---------- boarding ----------
void addToBoarding(passenger p) {
    BoardEntry e;
    e.p = p;
    e.arrival = arrivalCounter++;
    boardingPQ.push(e);
    cout << p.name << " added to the boarding queue." << endl;
}
void showBoardingQueue() {
    if (boardingPQ.empty()) {
        cout << "Boarding queue is empty." << endl;
        return;
    }
    // copy the heap so the original stays untouched
    priority_queue<BoardEntry, vector<BoardEntry>, BoardCompare> temp = boardingPQ;
    int i = 1;
    while (!temp.empty()) {
        passenger p = temp.top().p;
        cout << i << ". " << p.name;
        if (p.travelClass == BUSINESS) cout << " (Business)" << endl;
        else cout << " (Economy)" << endl;
        temp.pop();
        i++;
    }
}
bool boardNext() {
    if (boardingPQ.empty()) {
        cout << "Nobody left in the boarding queue." << endl;
        return false;
    }
    BoardEntry e = boardingPQ.top();
    boardingPQ.pop();
    boardedStack.push(e);
    loadLuggage(e.p.passport);
    cout << e.p.name << " boarded the plane." << endl;
    return true;
}
void boardAll() {
    while (boardNext()) {
    }
}
void undoLastBoarding() {
    if (boardedStack.empty()) {
        cout << "No boarding to undo." << endl;
        return;
    }
    BoardEntry e = boardedStack.top();
    boardedStack.pop();
    boardingPQ.push(e);
    // [تعديل 2] نشيل الشنطة بس لو هي بتاعة نفس الراكب اللي بنعمله Undo
    // (لو اتعمل Unload قبلها، الشنطة اللي فوق ممكن تكون بتاعة راكب تاني)
    if (!luggageStack.empty() && luggageStack.top() == e.p.passport)
        luggageStack.pop();
    cout << "Boarding of " << e.p.name << " was undone." << endl;
}

// ---------- landing ----------
void requestLanding(string flight) {
    LandNode* n = new LandNode;
    n->flight = flight;
    n->next = NULL;

    if (landTail == NULL) {
        landHead = n;
        landTail = n;
    } else {
        landTail->next = n;
        landTail = n;
    }
    cout << "Flight " << flight << " is waiting to land." << endl;
}
void landNext() {
    if (landHead == NULL) {
        cout << "No flights waiting to land." << endl;
        return;
    }
    LandNode* temp = landHead;
    landHead = landHead->next;
    if (landHead == NULL)
        landTail = NULL;
    cout << "Flight " << temp->flight << " has landed." << endl;
    delete temp;
}
void showLandingQueue() {
    if (landHead == NULL) {
        cout << "Landing queue is empty." << endl;
        return;
    }
    LandNode* cur = landHead;
    int i = 1;
    while (cur != NULL) {
        cout << i << ". " << cur->flight << endl;
        cur = cur->next;
        i++;
    }
}

// ---------- menu ----------
void menuBoarding() {
    int choice;
    do {
        cout << "\n===== Boarding & Landing =====" << endl;
        // [تعديل 1] اتشال اختيار "Add passenger to boarding queue"،
        // لأن الراكب بيدخل البوردنج أوتوماتيك من checkIn بتاع هاجر، والأرقام اتعدلت
        cout << "1. Show boarding queue" << endl;
        cout << "2. Board next passenger" << endl;
        cout << "3. Board all passengers" << endl;
        cout << "4. Undo last boarding" << endl;
        cout << "5. Unload last luggage" << endl;
        cout << "6. Request landing" << endl;
        cout << "7. Land next flight" << endl;
        cout << "8. Show landing queue" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) showBoardingQueue();
        else if (choice == 2) boardNext();
        else if (choice == 3) boardAll();
        else if (choice == 4) undoLastBoarding();
        else if (choice == 5) unloadLuggage();
        else if (choice == 6) {
            string f;
            cout << "Flight number: ";
            cin >> f;
            requestLanding(f);
        }
        else if (choice == 7) landNext();
        else if (choice == 8) showLandingQueue();
    } while (choice != 0);
}

// -----------wait list & check in-----------------
unordered_map<string, passenger> passengers;
unordered_map<string, WaitlistNode*> waitlistMap;
unordered_set<string> bookedPassports; // avoid duplicating in booking for a passenger

WaitlistNode* waitHead = nullptr;
WaitlistNode* waitTail = nullptr;
int seatCapacity = 100; // total seats
int bookedCount = 0;    // booked seats
vector<string> freeSeats;
int seatCounter = 0;   
string takeSeat() {
    if (!freeSeats.empty()) {
        string s = freeSeats.back();
        freeSeats.pop_back();
        return s;
    }
    seatCounter++;
    return "S" + to_string(seatCounter);
}

void addtowaitlist(const string& passport) {
    if (passengers.find(passport) == passengers.end()) {
        return;
    }
    if (waitlistMap.count(passport)) {
        return;
    }
    WaitlistNode* node = new WaitlistNode(passport);
    if (waitTail == nullptr) {
        waitTail = waitHead = node;
    }
    else {
        node->prev = waitTail;
        waitTail->next = node;
        waitTail = node;
    }
    waitlistMap[passport] = node;
}
bool bookseat(const string& passport) {
    auto it = passengers.find(passport);
    if (it == passengers.end()) {
        return false;
    }
    // [تعديل 5] كانت ناقصة ||
    if (waitlistMap.count(passport) || bookedPassports.count(passport)) {
        return false;
    }
    if (bookedCount < seatCapacity) {
        bookedCount++;
        bookedPassports.insert(passport);
        it->second.hasBooking = true;
        it->second.seatnumber = takeSeat();   // [تعديل 3]
        return true;
    }
    addtowaitlist(passport);
    return true;
}
void showwaitlist() {
    WaitlistNode* curr = waitHead;
    if (curr == nullptr) {
        cout << "empty list!\n";
        return;
    }
    while (curr != nullptr) {
        cout << curr->passport;
        if (curr->next != nullptr) {
            cout << " <-> ";
        }
        curr = curr->next;
    }
    cout << "\n";
}

bool removeFromWaitlist(const string& passport) {
    auto it = waitlistMap.find(passport);
    if (it == waitlistMap.end()) {
        return false;
    }

    WaitlistNode* node = it->second;

    if (node->prev != nullptr) {
        node->prev->next = node->next;
    }
    else {
        waitHead = node->next;
    }

    if (node->next != nullptr) {
        node->next->prev = node->prev;
    }
    else {
        waitTail = node->prev;
    }

    waitlistMap.erase(it);
    delete node;
    return true;
}
bool cancelBooking(const string& passport) {
    auto it = passengers.find(passport);
    // [تعديل 5] كانت ناقصة ||
    if (it == passengers.end() || !bookedPassports.count(passport)) {
        return false;
    }

    string freedSeat = it->second.seatnumber;
    bookedPassports.erase(passport);

    // تصفير بيانات الراكب اللي لغى
    it->second.hasBooking = false;
    it->second.seatnumber = "";
    it->second.checkedIn = false;

    // لو فيه حد في الانتظار، نرقيه لنفس المقعد
    if (waitHead != nullptr) {
        string nextPassport = waitHead->passport;
        removeFromWaitlist(nextPassport);

        auto nextIt = passengers.find(nextPassport);
        if (nextIt != passengers.end()) {
            bookedPassports.insert(nextPassport);
            nextIt->second.hasBooking = true;
            nextIt->second.seatnumber = freedSeat;
            nextIt->second.checkedIn = false;
        }
        return true;
    }

    // مفيش حد في الانتظار: الكرسي رجع فاضي
    bookedCount--;
    freeSeats.push_back(freedSeat);   // [تعديل 3] نحفظ الكرسي عشان يتدّي لأول حجز جاي
    return true;
}
bool checkIn(const string& passport) {
    auto it = passengers.find(passport);
    if (it == passengers.end()) {
        return false;
    }
    if (!bookedPassports.count(passport) || !it->second.hasBooking) {
        return false;
    }
    if (it->second.checkedIn) {
        return false; // he checked in before
    }

    it->second.checkedIn = true;
    addToBoarding(it->second);   // passenger goes to the boarding queue
    return true;
}
bool deletePassenger(const string& passport) {
    auto it = passengers.find(passport);
    if (it == passengers.end()) {
        return false;
    }
    if (bookedPassports.count(passport)) {
        cancelBooking(passport);
    }
    else if (waitlistMap.count(passport)) {
        removeFromWaitlist(passport);
    }

    passengers.erase(it);
    return true;
}
// parameter جديد للدرجة، وقيمته الافتراضية Economy
// فالنداء القديم addPassenger("P1", "Sara") لسه شغال زي ما هو
bool addPassenger(const string& passport, const string& name, TravelClass tc = ECONOMY) {
    if (passengers.find(passport) != passengers.end()) {
        return false;
    }
    passenger p;
    p.passport = passport;
    p.name = name;
    p.travelClass = tc;   // [تعديل 1]
    p.seatnumber = "";
    p.hasBooking = false;
    p.checkedIn = false;

    passengers[passport] = p;
    return true;
}
passenger* searchPassenger(const string& passport) {
    auto it = passengers.find(passport);
    if (it == passengers.end()) {
        return nullptr;
    }
    return &(it->second);
}
bool updatePassengerName(const string& passport, const string& newName) {
    auto it = passengers.find(passport);
    if (it == passengers.end()) {
        return false;
    }
    it->second.name = newName;
    return true;
}
void showAllPassengers() {
    for (const auto& entry : passengers) {
        const passenger& p = entry.second;
        cout << p.passport << " | " << p.name
            << " | Seat: " << (p.seatnumber.empty() ? "-" : p.seatnumber)
            << " | Class: " << (p.travelClass == BUSINESS ? "BUSINESS" : "ECONOMY")
            << " | CheckedIn: " << (p.checkedIn ? "Yes" : "No") << "\n";
    }
}

void menuPassengers() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n===== Passengers & Booking =====" << endl;
        cout << "1. Add passenger" << endl;
        cout << "2. Book seat" << endl;
        cout << "3. Cancel booking" << endl;
        cout << "4. Check-in" << endl;
        cout << "5. Show waitlist" << endl;
        cout << "6. Show all passengers" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        cin >> choice;
        string passport, name;
        if (choice == 1) {
            int b;
            cout << "Passport: ";
            cin >> passport;
            cout << "Name: ";
            getline(cin >> ws, name);
            cout << "Business class? (1 = yes, 0 = no): ";
            cin >> b;
            TravelClass tc = (b == 1) ? BUSINESS : ECONOMY;
            cout << (addPassenger(passport, name, tc) ? "Added\n" : "Failed\n");
        }
        else if (choice == 2) {
            cout << "Passport: ";
            cin >> passport;
            cout << (bookseat(passport) ? "Booked/Waitlisted\n" : "Failed\n");
        }
        else if (choice == 3) {
            cout << "Passport: ";
            cin >> passport;
            cout << (cancelBooking(passport) ? "Cancelled\n" : "Failed\n");
        }
        else if (choice == 4) {
            cout << "Passport: ";
            cin >> passport;
            cout << (checkIn(passport) ? "Checked in\n" : "Failed\n");
        }
        else if (choice == 5) {
            showwaitlist();
        }
        else if (choice == 6) {
            showAllPassengers();
        }
    }
}

// ---------- routes & cities ----------
struct Route{
    int prices;
    string To;
};
unordered_map<string,vector<Route>>Cities;
string tolowerCase(string city){
    for(auto &x:city){
       x= tolower(x);
    }
    return city;
}
void addCity(const string & City){
  string low = tolowerCase(City);
    auto it =Cities.find(low);
  if( it !=Cities.end()){
     cout<<"City has been inserted before "<< endl;
  }
  else{
   Cities.insert({low,vector<Route>()});
   cout<<"City added successfully"<<endl;
  }
}
void addRoute(const string& from ,const string &to,int price){
string fromLower=tolowerCase(from);
string toLower=tolowerCase(to);
auto it_1 =Cities.find(fromLower);
auto it_2 =Cities.find(toLower);
if(price<=0){
    cout<<"Price must be positive"<<endl;
    return;
}
if(it_1==Cities.end()){
   cout<<fromLower<<" city is not found"<<endl;
   return;
}
if(it_2==Cities.end()){
   cout<<toLower<<" city is not found"<<endl;
   return;
}
if(it_1==it_2){
    cout<<" cities need to be different"<<endl;
    return;
  }
for(auto x:it_1->second){
     if(x.To==toLower){
        cout<<"Route has been inserted before"<<endl;
       return;
    }
   } 
    Cities[it_1->first].push_back({price,toLower});
    cout<<"Route added successfully"<<endl;
}
void showRoutes(){
     if(Cities.empty()){
          cout<<"No cities"<<endl;
          return;   
        }
    for(auto s:Cities){
        cout<<s.first<<" -> ";
        if(s.second.empty()){
          cout<<"No flights ";
       }
       else{
        bool first=true;
        for(auto show:s.second){
            if(first==false){
              cout<<" , ";
            }
      cout<<show.To<<" ("<<show.prices<<")";
      first=false;

        }
    }
        cout<<endl;
    }
}
void directFlightsFrom(const string & city){
    string fromLower=tolowerCase(city);
    auto it_1 =Cities.find(fromLower);
    if(it_1==Cities.end()){
   cout<<fromLower<<" : city is not found"<<endl;
   return;
}
    if(it_1->second.empty()){
          cout<<"No direct flights from "<<it_1->first<<endl;
          return;
       }
       else{
       cout<<"Direct flights from : "<<it_1->first<<endl;
         for(auto s:it_1->second){
        cout<<" -> "<<s.To<<" ("<<s.prices<<")"<<endl;
    }
}
}
   void removeRoute(const string& from ,const string &to){
    string fromLower=tolowerCase(from);
    string toLower=tolowerCase(to);
    auto it_1 =Cities.find(fromLower);
if(it_1==Cities.end()){
   cout<<fromLower<<" city is not found"<<endl;
   return;
}
for(int i=0;i<(int)it_1->second.size();i++){
     if(it_1->second[i].To == toLower){
       it_1->second.erase(it_1->second.begin()+i);
       cout<<"Route has been removed "<<endl;
        return;
    }
    }
    cout<<"No route from "<<it_1->first<<" to "<<toLower<<endl;
}
void findMinTransit(const string& from ,const string &to){
    string fromLower=tolowerCase(from);
    string toLower=tolowerCase(to);
    auto it_1 =Cities.find(fromLower);
    auto it_2 =Cities.find(toLower);
    if(it_1==Cities.end()){
   cout<<fromLower<<" city is not found"<<endl;
   return;
}
if(it_2==Cities.end()){
   cout<<toLower<<" city is not found"<<endl;
   return;
}
if(it_1==it_2){
    cout<<" cities need to be different"<<endl;
    return;
  }
  //BFS
queue<string>Q;
unordered_set<string> visited;
unordered_map<string,string> Parent;
Q.push(fromLower);
visited.insert(fromLower);
while (!Q.empty()) {
string current = Q.front();
Q.pop();
if(current==toLower){
    break;
}
for (auto r : Cities[current]) {
if (!visited.count(r.To)) {
visited.insert(r.To) ;
Parent[r.To]=current;
Q.push(r.To);
}
}
}
if(visited.count(toLower)==0){
    cout<<"No route from "<<it_1->first<<" to "<<it_2->first<<endl;
    return;
}
//Shortest path
 stack<string>s;
 string city=toLower;
 int Totalprice=0;
 while(city!=fromLower){
   s.push(city);
   string prev=Parent[city];
   for(auto r:Cities[prev]){
    if(city==r.To){
        Totalprice+=r.prices;
        break;
    }
   }
   city=prev;
 }
 s.push(fromLower);
 int Transit =s.size()-2;
  cout<<"Shortest route: ";
  bool first=true;
 while(!s.empty()){
            if(first==false){
              cout<<" -> ";
            }
     cout << s.top();
    s.pop();
    first=false;
 }
 cout << endl;
 cout<<"Transits: "<<Transit<<"  ";
if(Transit==0){
    cout<<"(Direct flight)";
}
cout << endl;
 cout<<"Total price: "<<Totalprice<<endl;
}
//Dijkstra to find the cheapest flight
void findCheapestRoute(const string& from ,const string &to){
priority_queue<pair<int,string>, vector<pair<int,string>>, greater<pair<int,string>>>pq;
 string fromLower=tolowerCase(from);
    string toLower=tolowerCase(to);
    auto it_1 =Cities.find(fromLower);
    auto it_2 =Cities.find(toLower);
    if(it_1==Cities.end()){
   cout<<fromLower<<" city is not found"<<endl;
   return;
}
if(it_2==Cities.end()){
   cout<<toLower<<" city is not found"<<endl;
   return;
}
if(it_1==it_2){
    cout<<" cities need to be different"<<endl;
    return;
  }
  unordered_map<string,int> dist;
  unordered_map<string,string> parent;
  dist[fromLower]=0;
 pq.push({0, fromLower});
 while(!pq.empty()){
    auto top=pq.top();
    pq.pop();
    int cost=top.first;
    string current = top.second;
    if(cost>dist[current]){
        continue;
    }
    if(current==toLower){
    break;
}
 for (auto r : Cities[current]) {
    int newCost = cost + r.prices;
if (dist.count(r.To)==0 || newCost<dist[r.To]) {
dist[r.To]=newCost;
parent[r.To]=current;
pq.push({newCost,r.To});
}
}
 }
// cout << endl;
if(dist.count(toLower)==0){
    cout<<"No route from "<<it_1->first<<" to "<<it_2->first<<endl;
    return;
}
stack<string>s;
 string city=toLower;
 while(city!=fromLower){
   s.push(city);
   city=parent[city];
 }
 s.push(fromLower);
  cout<<"Cheapest route: ";
  bool first=true;
 while(!s.empty()){
            if(first==false){
              cout<<" -> ";
            }
     cout << s.top();
    s.pop();
    first=false;
 }
 cout << endl;
 cout<<"Total price: "<<dist[toLower]<<endl;

}
void searchTrip(const string& from ,const string &to){
    string fromLower=tolowerCase(from);
    string toLower=tolowerCase(to);
     auto it_1 =Cities.find(fromLower);
    auto it_2 =Cities.find(toLower);
    if(it_1==Cities.end()){
   cout<<fromLower<<" city is not found"<<endl;
   return;
}
if(it_2==Cities.end()){
   cout<<toLower<<" city is not found"<<endl;
   return;
}
if(it_1==it_2){
    cout<<" cities need to be different"<<endl;
    return;
  }
    cout<<"Trip from " +fromLower+" to " +toLower<<endl;
    cout<<"------Fewest stops------"<<endl;
    findMinTransit(from,to);
    cout<<"------Cheapest------"<<endl;
    findCheapestRoute(from,to);
}
void menuRoutes(){
    int choice=-1;
    do{
        cout<<"\n===== Flights & Routes =====" << endl;
        cout << "1. Add city" << endl;
        cout << "2. Add route" << endl;
        cout << "3. Remove route" << endl;
        cout << "4. Show all routes" << endl;
        cout << "5. Direct flights from a city" << endl;
        cout << "6. Search trip (fewest stops & cheapest)" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        cin >> choice;
      if (choice == 1) {
        string city;
       cout << "city: ";
        getline(cin >> ws, city);
         addCity(city);
      }
        else if (choice == 2) {
             string from, to;
             int price;

        cout << "From: ";
        getline(cin >> ws, from);
        cout << "To: ";
        getline(cin >> ws, to);
        cout << "Price: ";
         cin >> price;
         addRoute(from,to,price);
        }
        else if (choice == 3){ 
        string from, to;
        cout << "From: ";
        getline(cin >> ws, from);
        cout << "To: ";
        getline(cin >> ws, to);
            removeRoute(from ,to);
        }
        else if (choice == 4) showRoutes();
        else if (choice == 5) {
        string city;
        cout << "city: ";
        getline(cin >> ws, city);
        directFlightsFrom(city);
        }
        else if (choice == 6) {
         string from, to;
        cout << "From: ";
        getline(cin >> ws, from);
        cout << "To: ";
        getline(cin >> ws, to);   
         searchTrip(from,to);
        }
    } while (choice != 0);    
}
// ---------- sample data, full scenario & main menu ----------
void loadSampleData() {
    addCity("Cairo"); addCity("Istanbul"); addCity("Dubai");
    addCity("Tokyo"); addCity("Kuwait"); addCity("Rome");
    addRoute("Cairo", "Rome", 5000);
    addRoute("Cairo", "Kuwait", 90000);
    addRoute("Cairo", "Istanbul", 4000);
    addRoute("Cairo", "Dubai", 200000);
    addRoute("Istanbul", "Dubai", 30000);
    addRoute("Istanbul", "Rome", 19000);
    addRoute("Rome", "Tokyo", 12000);
    addRoute("Kuwait", "Tokyo", 23450);
}

void testFullScenario() {
    cout << "\n===== 1) Search a trip =====" << endl;
    loadSampleData();
    searchTrip("Cairo", "Dubai");

    cout << "\n===== 2) Passengers & booking =====" << endl;
    seatCapacity = 2;
    addPassenger("P1", "Sara", BUSINESS);
    addPassenger("P2", "Mona", ECONOMY);
    addPassenger("P3", "Nour", BUSINESS);
    addPassenger("P4", "Salma", ECONOMY);
    bookseat("P1");
    bookseat("P2");
    bookseat("P3");   // waitlist
    bookseat("P4");   // waitlist
    cout << "Waitlist: ";
    showwaitlist();

    cancelBooking("P1");   // Nour takes Sara's seat
    cout << "Waitlist after cancel: ";
    showwaitlist();
    showAllPassengers();

    cout << "\n===== 3) Check-in & boarding =====" << endl;
    checkIn("P2");   // Mona (Economy) first
    checkIn("P3");   // Nour (Business) second
    showBoardingQueue();   // Nour first, she is Business
    boardAll();

    cout << "\n===== 4) Landing =====" << endl;
    requestLanding("MS101");
    requestLanding("EK202");
    landNext();
    showLandingQueue();
}

void mainMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n===== Airport System =====" << endl;
        cout << "1. Flights & routes" << endl;
        cout << "2. Passengers & booking" << endl;
        cout << "3. Boarding & landing" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) menuRoutes();
        else if (choice == 2) menuPassengers();
        else if (choice == 3) menuBoarding();
    }
}

int main() {
    // التسليم: البرنامج يفتح على المنيو، وفيه مدن ورحلات جاهزة
    loadSampleData();
    mainMenu();

    // الفيديو: سيناريو كامل لوحده (حطي // قدام السطرين اللي فوق)
    // testFullScenario();

    return 0;
}
