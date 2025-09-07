#include "Vector.h"



Vector:: Vector(std::string array){
    int commas=1;
    for (int i=0; i<array.length(); i++){
        if (array[i]==',') ++commas;
    }
    
    size=commas;
    for (int i=0; i<array.length(); i++){
        if (array[i]=='[' || array[i]==',') array[i]=' ';
    }

    this->array = new double[size];
    std::stringstream copy(array);
    double take;
    int i=0;
    while (copy >> take ){
        this->array[i]=take;
        i++;
    }
}


Vector::Vector(const Vector& other){
    size= other.size;
    array= new double[size];
    for (int i=0; i<size; i++){
        array[i]=other.array[i];
    }
}

Vector::Vector(const double* array, int size){
    if (size==-1 || array==NULL){
        this->array=NULL;
        this -> size= 0;
    }else{
        this->size=size;
        this ->array =new double[size];
        for (int i=0; i<size; i++){
            this->array[i]=array[i];
        }
    }
}

Vector::~Vector(){
    delete [] array;
    array=NULL;
}

double*  Vector::getArray() const{
    return array;
}

int Vector::getSize() const{
    return size;
}

double Vector::fromStringToDouble(std::string v){
    std::stringstream s(v);
    double number;
    s >> number;
    return number;
}

std::string Vector:: fromDoubleToString(double v){
    std::stringstream st;
    st << v;
    std::string in;
    st >> in;
    if (in.find('.')>in.length()-1) in+=".0";
    return in;

}
const std::string Vector:: toString() const{
    std::string out="[";
    for (int i=0; i<size; i++){
        out+= fromDoubleToString(array[i]);
        if (i!=size-1){
            out+=",";
        }
    }
    out+="]";
    return out;
}

double Vector::get(int index) const{
    if (index<0 || index>=size) return 0;
    return(array[index]);
}

bool Vector::equal(const Vector& other) const{
    if (this->size!=other.size) return false;
    for (int i=0; i<this->size; i++){
        if (array[i]!=other.array[i]) return false;
    }
    return true;
}