#include "Player.h"

Player::Player(std::string name, int health, int power, int speed){
    this->name=name;
    this->health=health;
    this->power=power;
    this->speed=speed;
    dice= new RandomNumberGenerator(health*power*speed+health+power+speed);
}

Player::Player(const Player& other){
    name=other.name;
    health=other.health;
    power=other.power;
    speed=other.speed;
    dice= new RandomNumberGenerator(*other.dice);
}

Player& Player::operator=(const Player& other){
    if (this==&other) return *this;
    if (dice!=NULL)delete dice;

    name=other.name;
    health=other.health;
    power=other.power;
    speed=other.speed;
    dice= new RandomNumberGenerator(*other.dice);
    return *this;
}

Player::~Player(){
    delete dice;
}

std::ostream& operator<<(std::ostream& os, const Player& player){
    os<< static_cast<std::string>(player);
    return os;
}

Player::operator std::string() const{
    std::stringstream out;
    out<< name<<":health="<<health<<",power="<<power<<",speed="<<speed;
    return out.str();
}


void Player::changeHealth(int change){
    this->health+=change;
}
void Player::changePower(int change){
    this->power+=change;
}
void Player::changeSpeed(int change){
    this->speed+=change;
}
std::string Player::getName(){
    return name;
}
int Player::getHealth(){
    return health;
}