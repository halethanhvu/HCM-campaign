#include "hcmcampaign.h"

////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
////////////////////////////////////////////////////////////////////////

// Unit methods
Unit::Unit(int quantity, int weight, Position pos)
: quantity(quantity), weight(weight), pos(pos){
}

Position Unit::getCurrentPosition() const {
    return pos;
}

// Vehicles methods
Vehicle::Vehicle(int quantity, int weight, const Position pos, VehicleType vehicleType) 
    : Unit(quantity, weight, pos), vehicleType(vehicleType) {
}

int Vehicle::getAttackScore() {
    if (quantity <= 0) return 0;
    return ceil((static_cast<int>(vehicleType) * 304 + (quantity * weight)) / 30.0);
}

VehicleType Vehicle::getVehicleType() const{
    return vehicleType;
}

int Vehicle::getQuantity()const{
    return quantity;
}

void Vehicle::addQuantity(int amount){
    quantity += amount;
}

string Vehicle::str() const {
    string vehicleTypeStr;
    switch (vehicleType){
        case TRUCK: vehicleTypeStr = "TRUCK"; break;
        case MORTAR: vehicleTypeStr = "MORTAR"; break;
        case ANTIAIRCRAFT: vehicleTypeStr = "ANTIAIRCRAFT"; break;
        case ARMOREDCAR: vehicleTypeStr = "ARMOREDCAR"; break;
        case APC: vehicleTypeStr = "APC"; break;
        case ARTILLERY: vehicleTypeStr = "ARTILLERY"; break;
        case TANK: vehicleTypeStr = "TANK"; break;
    }
    stringstream result;
    result << "Vehicle[" << "vehicleType=" << vehicleTypeStr << "," 
    <<"quantity=" << to_string(quantity) << "," << "weight=" << to_string(weight)
    << "," << "position=" << pos.str() << "]";
    return result.str();
}

// Infantry methods
Infantry::Infantry(int quantity, int weight, const Position pos, InfantryType infantryType):
Unit(quantity, weight, pos), infantryType(infantryType){
}

bool isSquare(int number){
    if(number < 0)
        return false;
    int a = sqrt(number);
    return a*a == number;
}

int getQuantityHelper(int & quantity){
    int score = 0;
    int a = quantity;
    int b = 1975;
    int temp_a = 0;
    int temp_b = 0;

    while(a > 0){
        temp_a += a % 10;
        a /= 10;
    }
    while(b > 0){
        temp_b += b % 10;
        b /= 10;
    }
    int personalNumber = temp_a + temp_b;
    while(personalNumber > 0){
        score += personalNumber % 10;
        personalNumber /= 10;
    }

    if(score > 7 && quantity >= 7){
        quantity = ceil(quantity*1.2);
    }else if(score < 3 && quantity <= 3){
        quantity = ceil(quantity*0.9);
    }
    return quantity;
}

int Infantry::getAttackScore(){
    if(static_cast<int>(infantryType) == 4){
        if(isSquare(weight))
            weight += 75;
        
    }
    getQuantityHelper(quantity);
    return static_cast<int>(infantryType) * 56 + quantity * weight;
}

InfantryType Infantry::getInfantryType() const{
    return infantryType;
}

int Infantry::getQuantity() const{
    return quantity;
}

void Infantry::addQuantity(int amount){
    quantity += amount;
}

string Infantry::str() const{
    string infantryTypeStr;
    switch (infantryType){
        case SNIPER: infantryTypeStr = "SNIPER"; break;
        case ANTIAIRCRAFTSQUAD: infantryTypeStr = "ANTIAIRCRAFTSQUAD"; break;
        case MORTARSQUAD: infantryTypeStr = "MORTARSQUAD"; break;
        case ENGINEER: infantryTypeStr = "ENGINEER"; break;
        case SPECIALFORCES: infantryTypeStr = "SPECIALFORCES"; break;
        case REGULARINFANTRY: infantryTypeStr = "REGULARINFANTRY"; break;
    }
    stringstream result;
    result << "Infantry[" << "infantryType=" << infantryTypeStr 
    << ",quantity=" << to_string(quantity) << ",weight=" << to_string(weight)
    << ",position=" << pos.str() <<"]";



    return result.str();
}

// Army methods
    
Army::Army(Unit **unitArray, int size, string name, BattleField *battleField): 
    name(name), battleField(battleField){
    
    int tempLF = 0;
    int tempEXP = 0;
    vector<Unit*> newArray;
    // int n_size = 0;

    for (int i = 0; i < size; ++i) {
        Unit* unit = const_cast<Unit*>(unitArray[i]);
        Vehicle* v = dynamic_cast<Vehicle*>(unit);
        if(v){
            if (tempLF <= 1000){
                tempLF = tempLF + v ->getAttackScore();
                newArray.push_back(unit);
            }
        }

        Infantry* inf = dynamic_cast<Infantry*>(unit);
        if(inf){
            if (tempEXP <= 500){
                tempEXP = tempEXP + inf->getAttackScore();
                newArray.push_back(unit);
            } 
        }
    }

    this -> LF = tempLF;
    this -> EXP = tempEXP;
    unitList = new UnitList(LF, EXP);
    
    // Duyệt lại để insert đơn vị vào danh sách
    for (int i = 0; i < newArray.size(); ++i) {
        Unit* unit = newArray[i];
        if (Vehicle* v = dynamic_cast<Vehicle*>(unit)) {
            unitList->insert(new Vehicle(*v));
        } else if (Infantry* inf = dynamic_cast<Infantry*>(unit)) {
            unitList->insert(new Infantry(*inf));
        }
    }  
}

Army::Army(const Unit **unitArray, int size, string name, BattleField *battleField): 
    name(name), battleField(battleField){
    
    int tempLF = 0;
    int tempEXP = 0;
    vector<Unit*> newArray;
    int n_size = 0;

    for (int i = 0; i < size; ++i) {
        Unit* unit = const_cast<Unit*>(unitArray[i]);
        Vehicle* v = dynamic_cast<Vehicle*>(unit);
        if(v && tempLF <= 1000){
            tempLF += v -> getAttackScore(); // LF += unitArray[i] -> getAttackScore();
            newArray.push_back(unit);
            continue;
        }

        Infantry* inf = dynamic_cast<Infantry*>(unit);
        if(inf && tempEXP <= 500){
            tempEXP += inf -> getAttackScore(); // EXP += unitArray[i] -> getAttackScore();
            newArray.push_back(unit);
        }
    }

    this -> LF = tempLF;
    this -> EXP = tempEXP;
    unitList = new UnitList(LF, EXP);
    
    // Duyệt lại để insert đơn vị vào danh sách
    for (int i = 0; i < n_size; ++i) {
        unitList->insert(const_cast<Unit*>(newArray[i]));
    }  
}

int Army::getEXP(){
    return EXP;
}

void Army::setEXP(int EXP){
    this -> EXP = EXP;
}

int Army::getLF(){
    return LF;
}

void Army::setLF(int LF){
    this -> LF = LF;
}

vector<int> findClosestCombination(vector<int>& array, int target){
    int closestSum = -1;
    vector<int> bestCombination;

    int n = array.size();
    for (int i = 1; i < (1 << n); ++i) {
        vector<int> combination;
        int sum = 0;

        // Sinh tổ hợp tại vị trí i
        for (int j = 0; j < n; ++j) {
            if (i & (1 << j)) {
                combination.push_back(j);
                sum += array[j];
            }
        }

        // Kiểm tra nếu tổng lớn hơn target và gần nhất
        if ((sum > target) && (sum < closestSum || closestSum == -1)){
            closestSum = sum;
            bestCombination = combination;
        }
    }
    return bestCombination;
}

int getClosestFibo(int number){
    int a = 0, b = 1;
    while (b <= number){
        int temp = a + b;
        a = b;
        b = temp;
    }
    return b; 
}

void Army::recalculate_LF_EXP(int weight_rate, int quantity_rate){
    int tempLF = 0;
    int tempEXP = 0;

    Node* current = unitList -> getHead();
    while(current){
        Unit* unit = current -> unit;
        // Cập nhật lại weight và quantity cho phù hợp
        unit -> weight = weight_rate*(unit -> weight);
        unit -> quantity = quantity_rate*(unit -> quantity);

        if (Vehicle* v = dynamic_cast<Vehicle*>(unit)){
            tempLF += v -> getAttackScore();
        }
        else if (Infantry* inf = dynamic_cast<Infantry*>(unit)){
            tempEXP += inf -> getAttackScore();
        }

        current = current -> next;
    }

    // Giới hạn theo yêu cầu bài
    if (tempLF > 1000) tempLF = 1000;
    if (tempEXP > 500) tempEXP = 500;

    this -> LF = tempLF;
    this -> EXP = tempEXP;
}

void Army::removeWeakUnits() {
    UnitList* list = getUnitList();
    list->removeWeakUnits();
}

// Liberation Army methods
LiberationArmy::LiberationArmy(Unit** unitArray, int size, string name, BattleField* battleField)
    : Army(unitArray, size, name, battleField) {
   
}


void LiberationArmy::fight(Army* enemy, bool defense){
    vector<int> Ve;
    vector<int> In;
    int countIn = 0;
    // Trường hợp tấn công
    if (defense == false){
        Node* current = unitList->getHead();
        while(current){
            Unit* unit = current->unit;
            
            if (Vehicle* v = dynamic_cast<Vehicle*>(unit)){
                Ve.push_back(1.5*(v -> getAttackScore()));
            }
            else if (Infantry* inf = dynamic_cast<Infantry* >(unit)){
                In.push_back(1.5*(inf -> getAttackScore()));
                countIn++;
            }
            current = current -> next;
        }

        vector<int> combinationVe = findClosestCombination(Ve, enemy->getLF());
        vector<int> combinationIn = findClosestCombination(In, enemy->getEXP());
    
        if (!combinationIn.empty() || !combinationVe.empty()){
        // Xóa các phần tử Unit trong unitList tai index trong combination
        int count = 0;

        // Gom index cần xóa
        vector<int> indexToDelete;
        for (int indexUnit : combinationIn) {
            indexToDelete.push_back(indexUnit);
        }
        for (int indexUnit : combinationVe) {
            indexToDelete.push_back(indexUnit + countIn);
        }

        // Xóa từ index nhỏ tới lớn, giảm các index phía sau một đơn vị
        for (int k = 0, countDelete = 0; k < indexToDelete.size(); ++k, ++countDelete){
            int idx = indexToDelete[k] - countDelete;
            /* if (idx >= 0 && idx < unitList->getSize()) {
                unitList->deleteUnitAt(idx);
            } */
            unitList->deleteUnitAt(idx);
        }

        // thêm đơn vị quân sự của đối phương vào danh sách hiện có
        Node* ene_curr_head = enemy->getUnitList()->getHead();
        while(ene_curr_head){
            Unit* unit = ene_curr_head->unit;
            // Chỗ này thiếu bị in ra sai
            if (Vehicle* v = dynamic_cast<Vehicle*>(unit)) {
                unitList->insert(new Vehicle(*v));
            } else if (Infantry* inf = dynamic_cast<Infantry*>(unit)) {
                unitList->insert(new Infantry(*inf));
            }
            // unitList->insert(unit);
            ene_curr_head = ene_curr_head -> next;
        }

        // chưa có xóa các đơn vị quân sự của đối phương
        for (int i = enemy->getUnitList()->getSize() - 1; i >= 0; --i) {
            enemy->getUnitList()->deleteUnitAt(i);
        }
        enemy->setEXP(0);
        enemy->setLF(0);

        this -> recalculate_LF_EXP();
        }else{
            // không xảy ra giao tranh
            recalculate_LF_EXP(0.9, 1);
        }
        // Xóa tất cả các phần tử của mảng cũ, khởi tạo lại vector
        Ve.clear();
        In.clear();
        combinationVe.clear();
        combinationIn.clear();
    }   

    // Trường hợp phòng thủ
    if (defense == true){
        Node* current = unitList -> getHead();
        while(current){
            Unit* unit = current -> unit;

            if (Vehicle* v = dynamic_cast<Vehicle*>(unit)){
                Ve.push_back(1.3*(v -> getAttackScore()));
            }
            else if (Infantry* inf = dynamic_cast<Infantry*>(unit)){
                In.push_back(1.3*(inf -> getAttackScore()));
            }
            current = current -> next;
        }

        int Lib_LF = 1.3*LF;
        int Lib_EXP = 1.3*EXP;
        int ene_LF = enemy->getLF();
        int ene_EXP = enemy->getEXP();

        bool flag_re_calculate = true;
        while(flag_re_calculate){
            if (Lib_LF > ene_LF && Lib_EXP > ene_EXP){
                // thêm đơn vị quân sự của đối phương vào danh sách hiện có
                Node* ene_curr_head = enemy->getUnitList()->getHead();
                while(ene_curr_head){
                    Unit* unit = ene_curr_head->unit;
                    if (Vehicle* v = dynamic_cast<Vehicle*>(unit)) {
                        unitList->insert(new Vehicle(*v));
                    } else if (Infantry* inf = dynamic_cast<Infantry*>(unit)) {
                        unitList->insert(new Infantry(*inf));
                    }
                    ene_curr_head = ene_curr_head -> next;
                }
                recalculate_LF_EXP();
                flag_re_calculate = false;
            } else if (Lib_LF < ene_LF && Lib_EXP < ene_EXP){
                // trường hợp chi viện.
    
            /* cập nhật mỗi đơn vị quân sự lên số Fibonanci gần nhất 
            rồi cập nhật lại 2 chỉ số chiến đấu và tiếp tục xét lại. */
            Node* current = unitList -> getHead();
            while(current){
                Unit* unit = current -> unit;
                unit -> quantity = getClosestFibo(unit -> quantity);
                current = current -> next;
            }
            recalculate_LF_EXP();
            flag_re_calculate = true;
            } else {
                // trường hợp không thất bại nhưng bị mất quân
                recalculate_LF_EXP(1, 0.9);
                flag_re_calculate = false;
            }
        }
    }
}

string LiberationArmy::str() const {
    stringstream result;
    result << "LiberationArmy[LF=" << to_string(LF) << ",EXP=" << to_string(EXP)
           << ",unitList=";
    if (unitList)
        result << unitList->str();
    else
        result << "nullptr";
    result << ",battleField=";
    if (battleField)
        result << battleField->str();
    else
        result << "";
    result << "]";
    return result.str();
}

// ARVN Army methods
ARVN::ARVN(Unit** unitArray, int size, string name, BattleField* battleField)
    : Army(unitArray, size, name, battleField) {

}

void ARVN::fight(Army* enemy, bool defense){
    if (defense == false){
        Node* current = unitList -> getHead();
        int index_D = 0;
        while(current){
            Unit* unit = current -> unit;
            current = current -> next;
            
            unit -> quantity = 0.8*(unit ->quantity);

            if (unit -> quantity == 1){
                unitList -> deleteUnitAt(index_D);
            }
            index_D++;
        }
        recalculate_LF_EXP();
    } else if (defense == true){
        enemy -> fight(this);
        recalculate_LF_EXP(1,0.8);
    }
}

string ARVN::str() const{
    stringstream result;
    result << "ARVN[LF=" << to_string(LF) << ",EXP=" << to_string(EXP)
           << ",unitList=";
    if (unitList)
        result << unitList->str();
    else
        result << "nullptr";
    result << ",battleField=";
    if (battleField)
        result << battleField->str();
    else
        result << "";
    result << "]";
    return result.str();
}

// UnitList methods
Node::Node(Unit* unit): unit(unit), next(nullptr) {}

bool UnitList::isSpecialNumber(int num, int base){
    int special = num;
    while (special > 0) {
        int digit = special % base;
        // Nếu chữ số khác 0 và không phải 1.
        if (digit != 0 && digit != 1) {
            return false;
        }
        special /= base;
    }
    return true;
}

UnitList::UnitList(int lf, int exp) : head(nullptr), tail(nullptr), size(0){
    int s = lf + exp;
    bool special = false;

    for (int base: {3, 5, 7}){
        if (isSpecialNumber(s, base)){
            special = true;
            break;
        }
    }

    capacity = special ? 12 : 8;
}

UnitList::~UnitList(){
    while (head != nullptr){
        Node* temp = head;
        head =  head -> next;
        delete temp -> unit; 
        delete temp;
    }
}

Node* UnitList::getHead(){
    return head;
}

void UnitList::addNodeToHead(Unit* unit) {
    Node* newNode = new Node(unit);
    newNode -> next = head;
    head = newNode;
    if (!tail) tail = newNode;
    size++;
}

void UnitList::addNodeToTail(Unit* unit){
    if (!unit) {
        std::cout << "addNodeToTail: unit is nullptr!" << std::endl;
        return;
    }
    Node* newNode = new Node(unit);
    if (!head){
        head = tail = newNode;
    }else{
        tail -> next = newNode;
        tail = newNode;
    }
    size++;
}

bool UnitList::insert(Unit *unit){
    if (size >= capacity) return false;

    // Neu la Vehicle, them vao cuoi danh sach
    if (Vehicle* vNew = dynamic_cast<Vehicle*>(unit)){
        Node* curr = head;
        while (curr){
            if (!curr->unit) {
                // Có thể in ra cảnh báo để debug
                break;
            }
            if (Vehicle* vExist = dynamic_cast<Vehicle*>(curr -> unit)){
                if (vExist->getVehicleType() == vNew -> getVehicleType()){
                    // Cap nhat so luong
                    vExist  -> addQuantity(vNew -> getQuantity());
                    delete unit; // Xoa unit vi khong them moi
                    return true;
                }
            }
            curr = curr -> next;
        }
        // Add node to the list
        addNodeToTail(unit);
        return true;
    }

    // Neu la Infantry, them vao dau danh sach
    if (Infantry* iNew = dynamic_cast<Infantry*>(unit)){
        Node* curr = head;
        while (curr) {
            if (Infantry* iExist = dynamic_cast<Infantry*>(curr -> unit)){
                if (iExist -> getInfantryType() == iNew ->getInfantryType()){
                    iExist -> addQuantity(iNew ->getQuantity());
                    delete unit;
                    return true;
                }
            }
            curr = curr -> next;
        }
    }
    addNodeToHead(unit);
    return true;

    // Neu khong phai Vehilce hoac Infantry
    delete unit;
    return false;
}

bool UnitList::isContain(VehicleType vehicleType){
    Node* curr = head;
    while (curr){
        if (Vehicle* v = dynamic_cast<Vehicle*>(curr -> unit)){
            if (v->getVehicleType() == vehicleType) return true;
        }
        curr = curr -> next;
    }
    return false;
}

bool UnitList::isContain(InfantryType infantryType){
    Node* curr = head;
    while (curr){
        if (Infantry* i = dynamic_cast<Infantry*>(curr->unit)){
            if (i->getInfantryType() == infantryType) return true;
        }
        curr = curr -> next;
    }
    return false;
}

void UnitList::deleteUnitAt(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index is out of range!");
    }

    Node* temp = nullptr;

    if (index == 0) {
        temp = head;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
    } else {
        Node* curr = head;
        for (int i = 0; i < index - 1; i++) {
            curr = curr->next;
        }
        temp = curr->next;
        curr->next = temp->next;
        if (temp == tail) {
            tail = curr;
        }
    }

    delete temp->unit;
    delete temp;
    size--;
}

void UnitList::removeWeakUnits(){
    Node* cur = head;
    Node* prev = nullptr;

    while (cur != nullptr){
        if (cur->unit->getAttackScore() <= 5){
            Node* toDelete = cur;

            if (prev == nullptr){
                // Xóa node đầu tiên
                head = cur -> next;
                if (head == nullptr){
                    tail = nullptr; // Cập nhật tail về nullptr nếu danh sách rỗng
                }
            } else {
                prev->next = cur->next;
                if (prev->next == nullptr){
                    tail = prev; // Cập nhật tail nếu xóa node cuối
                }
            }
            cur = cur->next;
            delete toDelete->unit;
            delete toDelete;
            size--;
        }else{
            prev = cur;
            cur = cur -> next;
        }
    }
}

int UnitList::getSize(){
    return size;
}

string UnitList::str()const{
    int vehicleCount = 0;
    int infantryCount = 0;
    stringstream result;

    Node* cur = head;

    // Đếm số lượng
    while (cur != nullptr){
        if (dynamic_cast<Vehicle*>(cur->unit)){
            vehicleCount++;
        }else if (dynamic_cast<Infantry*>(cur->unit)){
            infantryCount++;
        }
        cur = cur -> next;
    }

    result << "UnitList[count_vehicle=" << vehicleCount
    << ";count_infantry=" << infantryCount;
    // << ";";

    cur = head;
    // moi them doan nay
    if(cur != nullptr){
        result << ";";
    }
    while (cur != nullptr){
        result << cur->unit->str();
        if (cur->next != nullptr) {
            result << ",";
        }
        cur = cur -> next;
    }

    result << "]";
    return result.str();
}

Position::Position(int r, int c):r(r),c(c){
}

Position::Position(const string &str_pos){
    int row = 0, col = 0;

    size_t leftParen = str_pos.find('(');
    size_t comma = str_pos.find(',');
    size_t rightParen = str_pos.find(')');

    // Tách phần row
    for (size_t i = leftParen + 1; i < comma; ++i){
        if (isdigit(str_pos[i])){
            row = row * 10 + (str_pos[i] - '0');
        }
    }

    // Tách phần col
    for (size_t i = comma + 1; i < rightParen; ++i){
        if (isdigit(str_pos[i])){
            col = col * 10 + (str_pos[i] - '0');
        }
    }

    this -> r = row;
    this -> c = col;
}

int Position::getRow()const{
    return r;
}

int Position::getCol()const{
    return c;
}

void Position::setRow(int r){
    this -> r = r;
}

void Position::setCol(int c){
    this -> c = c;
}

string Position::str() const {
    return "(" + to_string(this->r) + "," + to_string(this->c) + ")";
}

// TerrainElement methods
TerrainElement::TerrainElement(Position pos) : pos(pos){}

TerrainElement::~TerrainElement(){}

Position TerrainElement::getPosition() const{
    return pos;
}

double distance(Position a, Position b){
    int dr = a.getRow() - b.getRow();
    int dc = a.getCol() - b.getCol();
    return sqrt(dr * dr + dc * dc);
}

Road::Road(Position pos) : TerrainElement(pos){}

void Road::getEffect(Army *army){
    // ko thay doi gi 
}

Mountain::Mountain(Position pos) : TerrainElement(pos){}

void Mountain::getEffect(Army *army){
    UnitList* list = army -> getUnitList();
    Node* cur = list -> getHead();

    while(cur){
        Position unitPos = cur -> unit -> getCurrentPosition();
        double dist = distance(this -> getPosition(), unitPos);

        if (LiberationArmy* lib = dynamic_cast<LiberationArmy*>(army)){
            if (dist <= 2){
                if (Infantry* inf = dynamic_cast<Infantry*>(cur->unit))
                    lib->setEXP(lib->getEXP() + static_cast<int>(inf->getAttackScore() * 0.3));
                if (Vehicle* veh = dynamic_cast<Vehicle*>(cur->unit))
                    lib->setLF(lib->getLF() - static_cast<int>(veh->getAttackScore()*0.1));
            }
        } else if (ARVN* arvn = dynamic_cast<ARVN*>(army)){
            if (dist <= 4){
                if (Infantry* inf = dynamic_cast<Infantry*>(cur->unit))
                    arvn->setEXP(arvn->getEXP() + static_cast<int>(inf->getAttackScore() * 0.2));
                if (Vehicle* veh = dynamic_cast<Vehicle*>(cur->unit))
                    arvn->setLF(arvn->getLF() - static_cast<int>(veh->getAttackScore() * 0.05));
            }
        }
        cur = cur -> next;
    }
}

River::River(Position pos) :TerrainElement(pos){}

void River::getEffect(Army *army){
    Node* cur = army->getUnitList()->getHead();

    while (cur){
        if (Infantry* inf = dynamic_cast<Infantry*>(cur->unit)){
            double dist = distance(this->getPosition(), inf->getCurrentPosition());
            if (dist <= 2){
                army->setEXP(army->getEXP() - static_cast<int>(inf->getAttackScore()*0.1));
            }
        }
        cur = cur-> next;
    }
}

Urban::Urban(Position pos) : TerrainElement(pos){}

void Urban::getEffect(Army *army){
    Node* cur = army->getUnitList()->getHead();

    while (cur){
        Position unitPos = cur->unit->getCurrentPosition();
        double dist = distance(this->getPosition(), unitPos);

        if (Infantry* inf = dynamic_cast<Infantry*>(cur->unit)) {
            InfantryType type = inf->getInfantryType();

            if (LiberationArmy* lib = dynamic_cast<LiberationArmy*>(army)) {
                if (dist <= 5 && (type == SPECIALFORCES || type == REGULARINFANTRY)) {
                    lib->setEXP(lib->getEXP() + (2 * inf->getAttackScore()) / static_cast<int>(dist));
                }
            } else if (ARVN* arvn = dynamic_cast<ARVN*>(army)){
                if (dist <= 3 && type == REGULARINFANTRY){
                    arvn->setEXP(arvn->getEXP() + (3* inf->getAttackScore())/(2 * static_cast<int>(dist)));
                }
            }
        }

        if (LiberationArmy* lib = dynamic_cast<LiberationArmy*>(army)){
            if (Vehicle* veh = dynamic_cast<Vehicle*>(cur->unit)){
                if (veh->getVehicleType() == ARTILLERY && dist <= 2){
                    lib->setLF(lib->getLF() - static_cast<int>(veh->getAttackScore()*0.5));
                }
            }
        }
        cur = cur->next;
    }
}

Fortification::Fortification(Position pos) : TerrainElement(pos){}

void Fortification::getEffect(Army *army){
    Node* cur = army->getUnitList()->getHead();

    while(cur){
        double dist = distance(this->getPosition(), cur->unit->getCurrentPosition());
        int delta = static_cast<int>(cur->unit->getAttackScore()*0.2);

        if (dist <= 2){
            if (LiberationArmy* lib = dynamic_cast<LiberationArmy*>(army)){
                lib->setLF(lib->getLF() - delta);
                lib->setEXP(lib->getEXP() - delta);
            } else if (ARVN* arvn = dynamic_cast<ARVN*>(army)){
                arvn->setLF(arvn->getLF() + delta);
                arvn->setEXP(arvn->getEXP() + delta);
            }
        }

        cur = cur->next;
    }
}

SpecialZone::SpecialZone(Position pos):TerrainElement(pos){}

void SpecialZone::getEffect(Army *army){
    Node* cur = army->getUnitList()->getHead();

    while (cur){
        double dist = distance(this->getPosition(), cur->unit->getCurrentPosition());

        if (dist <= 1){
            if (Vehicle* veh = dynamic_cast<Vehicle*>(cur->unit)){
                army->setLF(army->getLF() - veh->getAttackScore());
            } else if (Infantry* inf = dynamic_cast<Infantry*>(cur->unit)){
                army->setEXP(army->getEXP() - inf->getAttackScore());
            }
        }

        cur = cur -> next;
    }
}

// BattleField methods
BattleField::BattleField(int n_rows, int n_cols, vector<Position *> arrayForest,
    vector<Position *> arrayRiver, vector<Position *> arrayFortification,
    vector<Position *> arrayUrban, vector<Position *> arraySpecialZone)
    :n_rows(n_rows), n_cols(n_cols){
    
    // Khởi tạo toàn bộ là Road
    map = new TerrainElement**[n_rows];
    for (int i = 0; i < n_rows; i++){
        map[i] = new TerrainElement*[n_cols];
        for (int j = 0; j < n_cols; j++){
            map[i][j] = new Road(Position(i, j));
        }
    }

    // Gán các vị trí cụ thể theo từng loại TerrainElement
    for (Position* pos : arrayForest)
        setTerrainElement(*pos, new Mountain(*pos));

    for (Position* pos : arrayRiver)
        setTerrainElement(*pos, new River(*pos));

    for (Position* pos : arrayFortification)
        setTerrainElement(*pos, new Fortification(*pos));

    for (Position* pos : arrayUrban)
        setTerrainElement(*pos, new Urban(*pos));

    for (Position* pos : arraySpecialZone)
        setTerrainElement(*pos, new SpecialZone(*pos));
}

BattleField::~BattleField(){
    for (int i = 0; i < n_rows; i++){
        for (int j = 0; j < n_cols; j++)
            delete map[i][j];
        delete[] map[i];
    }
    delete[] map;
    map = nullptr;
}

void BattleField::setTerrainElement(Position pos, TerrainElement* element){
    int r = pos.getRow();
    int c = pos.getCol();
    if (r >= 0 && r < n_rows && c >= 0 && c < n_cols){
        delete map[r][c]; // Xóa địa hình cũ nếu có
        map[r][c] = element;
    }
}

TerrainElement* BattleField::getTerrainElementAt(Position pos) const {
    int r = pos.getRow();
    int c = pos.getCol();
    if (r >= 0 && r < n_rows && c >= 0 && c < n_cols)
        return map[r][c];
    return nullptr;
}

void BattleField::applyEffect(Army* army){
    for (int i = 0; i < n_rows; i++)
        for (int j = 0; j < n_cols; j++)
            map[i][j] -> getEffect(army);
}

string BattleField::str() const{
    stringstream result;
    result << "BattleField[n_rows=" << n_rows << ",n_cols=" << n_cols << "]";
    return result.str();
}

// Configuration methods

string checkUnitType(const string& unitName){
    if (unitName == "TRUCK" || unitName == "MORTAR" || unitName == "ANTIAIRCRAFT" ||
        unitName == "ARMOREDCAR" || unitName == "APC" || unitName == "ARTILLERY" || unitName == "TANK"){
        return "VehicleType";
    } 

    if (unitName == "SNIPER" || unitName == "ANTIAIRCRAFTSQUAD" || unitName == "MORTARSQUAD" ||
        unitName == "ENGINEER" || unitName == "SPECIALFORCES" || unitName == "REGULARINFANTRY"){
        return "InfantryType";
    }
    return "Unknown";
}

VehicleType stringToVehicleType(const string& unitName){
    if (unitName == "TRUCK")
        return TRUCK;
    else if (unitName == "MORTAR")
        return MORTAR;
    else if (unitName == "ANTIAIRCRAFT")
        return ANTIAIRCRAFT;
    else if (unitName == "ARMOREDCAR")
        return ARMOREDCAR;
    else if (unitName == "APC")
        return APC;
    else if (unitName == "ARTILLERY")
        return ARTILLERY;
    else if (unitName == "TANK")
        return TANK;
    return TRUCK;
}

InfantryType stringToInfantryType(const string& unitName){
    if (unitName == "SNIPER")
        return SNIPER;
    else if (unitName == "ANTIAIRCRAFTSQUAD")
        return ANTIAIRCRAFTSQUAD;
    else if (unitName == "MORTARSQUAD")
        return MORTARSQUAD;
    else if (unitName == "ENGINEER")
        return ENGINEER;
    else if (unitName == "SPECIALFORCES")
        return SPECIALFORCES;
    else if (unitName == "REGULARINFANTRY")
        return REGULARINFANTRY;
    return SNIPER;
}

void Configuration::PositionArray(const string& line, vector<Position*> &arr){
    size_t l = line.find('['), r = line.find(']');
    if (l == string::npos || r == string::npos) return;

    string content = line.substr(l + 1, r - l - 1); // "(1,2),(3,5)"
    stringstream ss(content);
    string posStr;

    while (getline(ss, posStr, ')')){
        size_t start = posStr.find('(');
        if (start != string::npos){
            string coordStr = posStr.substr(start) + ")"; // hoàn chỉnh lại chuỗi "(x,y)" để đưa vào mảng Postition.
            arr.push_back(new Position(coordStr));
        }
    }
}

void Configuration::UnitArr(const string& line){
    size_t l = line.find('['), r = line.find(']');
    if (l == string::npos || r == string::npos) return;

    string content = line.substr(l + 1, r - l - 1); // cắt nội dung giữa []
    stringstream ss(content);
    stringstream name_Unit;
    vector<Unit*> tempLiber;
    vector<Unit*> tempARVN;
    int position_r = 0;
    int position_c = 0;
    int quantity = 0;
    int weight = 0;
    
    int armyBelong = 0;
    int commaCount = 0;
    

    for(char c : content){
        if( c == '(' || c == ')'){
            continue;
        }

        // đặt lại dấu ',' về trạng thái ban đầu
        if(commaCount == 5){
            commaCount = 0;
        }

        if(isalpha(c)){
            name_Unit << c;
            continue;
        }

        if(isdigit(c) && c != ',' && commaCount == 0){
            quantity = quantity*10 + (c - '0');
            continue;
        }
        if(c == ','){
            commaCount++;
            continue;
        }
        
        if(isdigit(c) && c != ',' && commaCount == 1){
            weight = weight*10 + (c - '0');
            continue;
        }
        if(c == ','){
            commaCount++;
            continue;
        }

        if(isdigit(c) && c != ',' && commaCount == 2){
            position_r = position_r*10 + (c - '0');
            continue;
        }
        if(c == ','){
            commaCount++;
            continue;
        }

        if(isdigit(c) && c != ',' && commaCount == 3){
            position_c = position_c*10 + (c - '0');
            continue;
        }
        if(c == ','){
            commaCount++;
            continue;
        }

        Position pos(position_r, position_c);

        if(commaCount == 4 && isdigit(c)){
            // phan loai va reset tat ca ve trang thai ban dau
            armyBelong = c - '0';
            string unitName = name_Unit.str();
            Unit* unit = nullptr;
            if(checkUnitType(unitName) == "VehicleType"){
                unit = new Vehicle(quantity, weight, pos, stringToVehicleType(unitName));
            }
            else if (checkUnitType(unitName) == "InfantryType"){
                unit = new Infantry(quantity, weight, pos, stringToInfantryType(unitName));
            }
            
            if (unit){
                if (armyBelong == 0) tempLiber.push_back(unit);
                else tempARVN.push_back(unit);
            }
            position_r = 0;
            position_c = 0;
            quantity = 0;
            weight = 0;
            name_Unit.str("");
            name_Unit.clear();

            armyBelong = 0;
        }
    }

    // Lưu số lượng phần tử của mảng Unit
    numLiberationUnits = tempLiber.size();
    numARVNUnits = tempARVN.size();

    // Cấp phát mảng lưu các unit
    liberationUnits = new Unit*[tempLiber.size()];
    for (int i = 0; i < tempLiber.size(); i++)
        liberationUnits[i] = tempLiber[i];

    ARVNUnits = new Unit*[tempARVN.size()];
    for (int i = 0; i < tempARVN.size(); i++)
        ARVNUnits[i] = tempARVN[i];
}

Configuration::Configuration(const string& filepath){
    ifstream file(filepath);
    if(!file.is_open()){
        cout << "Không thể mở file cấu hình: " << endl;
        exit(1);
    }

    string line;
    while (getline(file, line)){
        if (line.find("NUM_ROWS=") == 0)
            n_rows = stoi(line.substr(9));
        else if (line.find("NUM_COLS=") == 0)
            n_cols = stoi(line.substr(9));
        else if (line.find("ARRAY_FOREST=") == 0)
            PositionArray(line, arrayForest);
        else if (line.find("ARRAY_RIVER=") == 0)
            PositionArray(line, arrayRiver);
        else if (line.find("ARRAY_FORTIFICATION=") == 0)
            PositionArray(line, arrayFortification);
        else if (line.find("ARRAY_URBAN=") == 0)
            PositionArray(line, arrayUrban);
        else if (line.find("ARRAY_SPECIAL_ZONE=") == 0)
            PositionArray(line, arraySpecialZone);
        else if (line.find("UNIT_LIST=") == 0)
            UnitArr(line); // thieu doan nay, hoan thien sau
        else if (line.find("EVENT_CODE=") == 0){
            int tempevent = stoi(line.substr(11));
            if(tempevent < 0){
                tempevent = 0;
            } else if (tempevent > 99){
                tempevent = tempevent%100;
            }
            eventCode = tempevent;
        }
    }
    file.close();
}

Configuration::~Configuration(){
    for (Position* pos : arrayForest)
        delete pos;
    for (Position* pos : arrayRiver)
        delete pos;
    for (Position* pos : arrayFortification)
        delete pos;
    for (Position* pos : arrayUrban)
        delete pos;
    for (Position* pos : arraySpecialZone)
        delete pos;

    // Xóa mảng Unit*
    // for (int i = 0; i < numLiberationUnits; ++i)
    //     delete liberationUnits[i];
    delete[] liberationUnits;

    // for (int i = 0; i < numARVNUnits; ++i)
    //     delete ARVNUnits[i];
    delete[] ARVNUnits;

}

int Configuration::getRow()const{return this->n_rows;}
int Configuration::getCol()const{return this->n_cols;}

vector<Position*> Configuration::getForest() const { return arrayForest;}
vector<Position*> Configuration::getRiver() const { return arrayRiver;}
vector<Position*> Configuration::getFortification() const { return arrayFortification;}
vector<Position*> Configuration::getUrban() const {return arrayUrban;}
vector<Position*> Configuration::getSpecialZone() const {return arraySpecialZone;}

Unit** Configuration::getLiberationUnits()const{
    return liberationUnits;
}

int Configuration::getNumLiberationUnits()const{
    return numLiberationUnits;
}

Unit** Configuration::getARVNUnits()const{
    return ARVNUnits;
}

int Configuration::getNumARVNUnits()const{
    return numARVNUnits;
}

int Configuration::getEventCode() const{
    return eventCode;
}

string Configuration::str() const{
    stringstream result;
    result << "[num_rows=" << n_rows << "," <<
    "num_cols="  << n_cols << ","
    << "arrayForest=[";

    for (size_t i = 0; i < arrayForest.size(); i++){
        result << arrayForest[i]->str();
        if (i != arrayForest.size() - 1) result << ",";
    }
    result << "],arrayRiver=[";
    for(size_t i = 0; i < arrayRiver.size(); i++){
        result << arrayRiver[i]->str();
        if (i != arrayRiver.size() - 1) result << ",";
    }
    result << "],arrayFortification=[";
    for(size_t i = 0; i < arrayFortification.size(); i++){
        result << arrayFortification[i]->str();
        if (i != arrayFortification.size() - 1) result << ",";
    }
    result << "],arrayUrban=[";
    for(size_t i = 0; i < arrayUrban.size(); i++){
        result << arrayUrban[i]->str();
        if (i != arrayUrban.size() - 1) result << ",";
    }
    result << "],arraySpecialZone=[";
    for (size_t i = 0; i < arraySpecialZone.size(); i++){
        result << arraySpecialZone[i]->str();
        if (i != arraySpecialZone.size() - 1) result << ",";
    }
    result << "],liberationUnits=[";

    for (int i = 0; i < numLiberationUnits; ++i) {
        result << liberationUnits[i]->str();
        if (i != numLiberationUnits - 1) {
            result << ",";
        }
    }

    result << "],ARVNUnits=[";

    for (int i = 0; i < numARVNUnits; ++i){
        result << ARVNUnits[i]->str();
        if (i != numARVNUnits - 1){
            result << ",";
        }
    }

    result << "],eventCode=" << eventCode << "]";

    return result.str();
}

// HCMCampaign methods

HCMCampaign::HCMCampaign(const string &config_file_path){
    config = new Configuration(config_file_path);

    battleField = new BattleField(
        config->getRow(),
        config->getCol(),
        config->getForest(),
        config->getRiver(),
        config->getFortification(),
        config->getUrban(),
        config->getSpecialZone()
    );

    liberationArmy = new LiberationArmy(
        config->getLiberationUnits(),
        config->getNumLiberationUnits(),
        "LiberationArmy",
        battleField
    );

    arvn = new ARVN(
        config->getARVNUnits(),
        config->getNumARVNUnits(),
        "ARVN",
        battleField
    );
}

HCMCampaign::~HCMCampaign() {
    delete liberationArmy;
    delete arvn;
    delete battleField;
    delete config;
}

void HCMCampaign::run(){
    // Áp hiệu ứng địa hình lên quân đội
    battleField->applyEffect(liberationArmy);
    battleField->applyEffect(arvn);

    // Xử lý mã sự kiện
    handleEvent(config->getEventCode());
    liberationArmy -> removeWeakUnits();
    arvn -> removeWeakUnits();
}

void HCMCampaign::handleEvent(const int &code)
{
    if (code < 75) {
        liberationArmy->fight(arvn);
    }
    else{
        arvn->fight(liberationArmy);
        liberationArmy->fight(arvn, true);
        arvn->fight(liberationArmy, true);
        liberationArmy->fight(arvn);
    }
}

string HCMCampaign::printResult()const{
    stringstream result;
    result << "LIBERATIONARMY[LF=" << liberationArmy -> getLF() << "," << "EXP=" << liberationArmy -> getEXP() << "]"
    << "-ARVN[LF=" << arvn -> getLF() << "," << "EXP=" << arvn -> getEXP() << "]";
    return result.str();
}

////////////////////////////////////////////////
/// END OF STUDENT'S ANSWER
////////////////////////////////////////////////