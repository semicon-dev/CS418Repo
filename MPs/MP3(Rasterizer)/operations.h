#include <cstdio>
#include <string>
#include <vector>

// > Forward declarations
struct vertexAttributes ;
class dataState ;
class vecState ;

// > Debugging utils
void printVectorNest(std::vector< std::vector<double> > vec) ; 

void printVector(std::vector<double> vec) ; 

void printVectorInt(std::vector<int> vec) ;

void printVectorNestInt(std::vector< std::vector<int> > vec) ;

void printSimpleVecs(std::vector<vecState>, bool pos, bool color, bool tex) ;

void printSimpleVec(vecState vec, bool pos, bool color, bool tex) ;

// void printVXAT(dataState state) ;

// > General functions
// void clearVXAT(struct vertexAttributes & VXAT) ; // > Init VXAT

// void positionVXAT(struct vertexAttributes & VXAT, std::vector<double> vec) ; // > Populate position values

// void colorVXAT(struct vertexAttributes & VXAT, std::vector<double> vec) ; // > Populate position values

// > Rasterization process functions (only handles position div by W)
void divByWViewportBasic(dataState & state) ;
void frustClip(dataState & state) ; 
// > Point operations
vecState subVecs(vecState p2, vecState p1, bool tex,  dataState& state) ; 
vecState addVecs(vecState p2, vecState p1, bool tex,  dataState& state) ; 
vecState scaleVec(vecState p1, double scale, bool inv, dataState& state) ; 


class triangle{

    public :
    // > Members - - -
    // - - - - - - - -


    // > Populate this
    std::vector<std::vector<int>> vertices ;
    std::vector<std::vector<double>> posVec ; 
    std::vector<std::vector<double>> colorVec ; 
    std::vector<std::vector<double>> texVec ; 

    void populateTriangles() ; 
    
};