//  > Main includes
#include <vector>
#include <string>
#include <fstream>
#include "./libs/uselibpng.h"
#include <cstdio>

// > MACROS
#define ATTRIBUTE_VEC_SIZE 10




// > Create a struct for holding data
class dataState {

    public :
    // > Members - - -
    // - - - - - - - -
    std::string filename ; 
    int wPix, hPix ; // > Width (x) and Hieght (y) of image
    Image * img ;

    // > Populate this
    
    std::vector<std::vector<double>> posVec ; 
    std::vector<std::vector<double>> colorVec ; 
    std::vector<std::vector<double>> texVec ; 
    std::vector<std::vector<double>> uniformMatrix ; // > For uniform matrix elective

    // > Set of vectors 
    std::vector<std::vector<double>> posVecW ; 
    std::vector<std::vector<double>> colorVecW ; // 0 t0 255
    std::vector<std::vector<double>> texVecW ; 

    // > CurTriangle for frustums
    // std::vector<vecState> curTriangle ; 

    // > Modes
    bool depth ; 
    bool sRGB ; 
    bool hyp ; // > div w
    int fsaa ; 
    bool cull ; 
    bool decals ;
    bool frustum ; // > Clipping
    bool alpha ;
    bool tex ; 
    bool elements ; 
    bool color4 ;
    bool uniform ; 

    // > Sizes
    int posSize ; 
    int colorSize ; 
    int texSize ; 
    int ptSize ; 
    
    // > Methods
    dataState() ; // > Constructor
    void saveImage() ;
    
    // > Elective Data
    // > Elements
    std::vector<std::vector<int>> elementVec ; // > Better be ints!!!
    // Depth
    std::vector<std::vector<double>> depthBuffer ; // > populate this during drawing


} ;

class vecState {
    public :
    // > Set of vectors 
   std::vector<double> pos ; 
   std::vector<double> color ; 
   std::vector<double> tex ;

   bool isPoint ;
   
    // > Methods
    vecState() ;
    void populateSimple(int offset, const dataState & state) ;
};




// > Functions


int parseFile(std::string filepath) ; 
