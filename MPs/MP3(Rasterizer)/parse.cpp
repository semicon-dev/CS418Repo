#include <string>
#include "operations.h"
#include "draw.h"
#include "parse.h"

// Functions for imgData class

// > Constructor
dataState::dataState(){
    
    // > Set state
    depth = false ;
    sRGB = false ;
    hyp = false ; // > At least by default, for the first couple
    fsaa = 0 ; 
    cull = false ;
    decals = false ; 
    frustum = false ; 
    tex = false ; 
    elements  = false ; 
    color4 = false ; 
    uniform = false ; 
    // > Set sizes
    posSize = 0 ; 
    colorSize = 0 ; 
    texSize = 0 ; 
    ptSize = 0 ; 
    
}

void dataState::saveImage(){
    // (*img).save("./outputs/test.png") ;
    (*img).save((this->filename).c_str()) ;
    return ;
}

vecState::vecState(){
    isPoint = false ;
    return ;
}

// > No div W for color, no texture
void vecState::populateSimple(int offset, const dataState & state){
    //printf("Entered populateSimple : offset : %d  \n", offset) ; // > DEBUG 
    //int size = (int)((state.posVecW).size()) ; // DEBUG
    //printf("Posvec size : %d \n", size) ; //DEBUG
    
    pos = state.posVecW[offset] ;
    //printf("Vector : \n") ;
    //printVector(state.colorVecW[offset]) ;

    color = state.colorVecW[offset] ;
    //printf("Copied Color Vector\n") ;
    //printVector(color) ;
}

// > Basic line parsing for multiple coordinates
std::vector< std::vector<double> > parseNumberLine(int coordSize, int stringOffset, std::string curLine){
    std::vector< std::vector<double> > returnVector ; 
    std::vector<double> saveVector ; 
    std::vector<double> curVector ; 
    std::string subString ;
    char curChar ;

    // > Parse data
    int it = stringOffset ; // > Track how far into string we are
    bool seen = false ; // > Track number of non space characters we have seen
    curChar = curLine[it] ; // > 
    while(curChar != '\0'){
        curChar = curLine[it] ; it ++ ; 
        if(curChar == ' '){ // We've reached a space
            if(curLine[it] == '\0'){break ;} // > Handle single trailing whitespace (not robust, but passable)
            if(curLine[it - 2] == ' '){ continue; } // > If simply stepping through spaces, get next char
            else{ // > we have reached the end of a number
                if(!seen){seen = true ; continue ;}
                // printf("substring to stod : %s \n", subString.c_str()) ; //!!DEBUG
                saveVector.push_back(std::stod(subString)) ;
                subString.clear() ; // > Clear substring 
                continue ;
            }   
        }
        subString += curChar ;
    }
    saveVector.push_back(std::stod(subString)) ;
    
    // > Organize data
    for(int i = 0 ; i < (int)saveVector.size() ; i ++) {
        curVector.push_back(saveVector[i]) ;
        if(((i + 1) % coordSize) == 0 ){
            returnVector.push_back(curVector) ; 
            curVector.clear() ; 
        }
    }
    
   // printVecNest(returnVector) ; // !!DEBUG!!
    
    return returnVector ; 
}

std::vector< std::vector<int> > parseNumberLineInt(int coordSize, int stringOffset, std::string curLine){
    std::vector< std::vector<int> > returnVector ; 
    std::vector<int> saveVector ; 
    std::vector<int> curVector ; 
    std::string subString ;
    char curChar ;

    // > Parse data
    int it = stringOffset ; // > Track how far into string we are
    bool seen = false ; // > Track number of non space characters we have seen
    curChar = curLine[it] ; // > 
    while(curChar != '\0'){
        curChar = curLine[it] ; it ++ ; 
        if(curChar == ' '){ // We've reached a space
            if(curLine[it - 2] == ' '){ continue; } // > If simply stepping through spaces, get next char
            else{ // > we have reached the end of a number
                if(!seen){seen = true ; continue ;}
                saveVector.push_back(std::stoi(subString)) ;
                subString.clear() ; // > Clear substring 
                continue ;
            }   
        }
        subString += curChar ;
    }
    saveVector.push_back(std::stoi(subString)) ;
    
    // > Organize data
    for(int i = 0 ; i < (int)saveVector.size() ; i ++) {
        curVector.push_back(saveVector[i]) ;
        if(((i + 1) % coordSize) == 0 ){
            returnVector.push_back(curVector) ; 
            curVector.clear() ; 
        }
    }

    return returnVector ; 
}


int parseFile(std::string filepath){
    // Create state variable - - - 
    dataState curDS ; // > Current data state variable

    // Read file - - -
    std::ifstream dataFile(filepath) ; 
    if(!dataFile.is_open()){
        // printf("Invalid File Path Input \n") ;  
        return -1 ; // > Path error
    }

    // Establish String and substring for parsing - - - 
    std::string curLine ; 
    std::string subString ; 
    char curChar ;
    int it = 0 ;

    // Get base PNG dimensions and name - - -
    std::getline(dataFile, curLine) ;
    subString = curLine.substr(0, 3) ; // "png"
    if(subString != "png"){return -2 ;} // > Format error

    // Extract Width and Height - - - 
    // NOTE : Non inclusive end points- note this
    // > Extract width
    it = 4 ; // Set iterator to be after png keyword
    curChar = curLine[it] ; // > Initialize or errors
    subString.clear() ;
    while(curChar != '\0'){
        curChar = curLine[it] ;
        subString += curChar ;
        it ++ ; 
        if(curChar == ' '){break ;} 
    }
    // printf("CurString: %s \n", subString.c_str()) ; //!!DEBUG!!
    curDS.wPix = std::stoi(subString) ;
    // > Extract height
    subString.clear() ;
    while(curChar != '\0'){
        curChar = curLine[it] ; 
        subString += curChar ;
        it ++ ; 
        if(curChar == ' '){break ;} 
    }
    curDS.hPix = std::stoi(subString) ;

    // Extract PNG Name - - - 
    curChar = curLine[it]; 
    subString.clear() ; 
    while(curChar != '\0'){ // NOTE : Go until string delimiter, not '\n' char
        curChar = curLine[it] ; 
        it ++ ; 
        if(curChar == ' '){continue ; }
        subString += curChar ; 
    }
    curDS.filename = subString ;
    
    // > Allocate space for PNG
    curDS.img = new Image(curDS.wPix, curDS.hPix) ; // Just to keep it dynamic, I think this needs to be a poitner, as image has no default constructor


    // > Main Data Retrieval Loop
    // - - - - - - - - - - - - - - - - - - -
    // struct vertexAttributes curVXAT ; 
    std::vector<std::vector<double>> dataVector ; // for storing space separated values neatly
    std::vector<std::vector<int>> intDataVector ; 
    int kMod = 0 ; // > Keyword modifier
    int kMod2 = 0 ; // > Potential other keyword modifier
    // clearVXAT(curVXAT) ; // > Pass by reference
    
    while(std::getline(dataFile, curLine)){

        // > POSITION
        if(curLine.substr(0,8) == "position"){
            //printf("Entered Position\n") ; //!!DEBUG
            // Find size
            kMod = std::stoi(curLine.substr(9,10)) ; 
            // printf("kmod = %d\n", kMod) ; //!!DEBUG
            curDS.posSize = kMod ;
            dataVector = parseNumberLine(kMod, 10, curLine) ; 
            // > Place data into position vector
            curDS.posVec = dataVector ;
            //printf("Completed Position\n") ; //!!DEBUG
            continue ;
        }

        // > COLOR
        if(curLine.substr(0,5) == "color"){
            //printf("Entered Color \n") ; //!!DEBUG
            kMod = std::stoi(curLine.substr(6,7)) ;
            curDS.colorSize = kMod ; 
            if(kMod == 4){
                curDS.color4 = true ; 
            } else{
                curDS.color4 = false ;
            }
            dataVector = parseNumberLine(kMod, 7, curLine) ;
            //printf("Completed Color\n") ;//!!DEBUG
            curDS.colorVec = dataVector ; 
            // printVectorNest(curDS.colorVec) ; // > DEBUG!!
            continue ;
        }

        // > TEXCOORD
        if(curLine.substr(0,8) == "texcoord"){
            continue ;
        }

        // > POINTSIZE
        if(curLine.substr(0,9) == "pointsize"){
            continue ;
        }
        // > UNIFORM MATRIX
        if(curLine.substr(0,13) == "uniformMatrix"){
            curDS.uniform = true ; 
            dataVector = parseNumberLine(4, 13, curLine) ;
            curDS.uniformMatrix = dataVector ; // > When drawing, multiply points by uniform matrix
        //     printf("Uniform mat copied\n") ; 
        //   printVectorNest(curDS.uniformMatrix) ; 
          
        //     printf("passed here\n") ; 
        }

        // > ELEMENTS
        if(curLine.substr(0,8) == "elements"){
            kMod = 3 ; 
            curDS.elements = true ; 
            intDataVector = parseNumberLineInt(kMod, 8, curLine) ;

           // printf("Testing data retrieval  \n") ; 
           // printVectorNestInt(intDataVector) ; 
            curDS.elementVec = intDataVector ; 
            continue ;
        }
        // > DEPTH
        if(curLine.substr(0,5) == "depth"){
            curDS.depth = true ; 
            // > CreateUnpopulated depth buffer \forall pixels
            // > Index DB[col][row]
            for(int i = 0 ; i < curDS.wPix ; i ++){
                curDS.depthBuffer.push_back(std::vector<double>()) ; // > need that () for default constructor
                for(int j = 0 ; j < curDS.hPix ; j++){
                    curDS.depthBuffer[i].push_back(1) ; // assume everything on far plane
                    // > Note that z values are provided ( via the course video)
                }
            }
            continue ;
        }
        // > sRGB
        if(curLine.substr(0,4) == "sRGB"){
            curDS.sRGB = true ; 
            // > Apply gamma pre-divby w rasterization step, not here
        }
        // > hyp
        if(curLine.substr(0,3) == "hyp"){
            curDS.hyp = true ; 
        }
        // > Frustum
        if(curLine.substr(0,7) == "frustum"){
            curDS.frustum = true ; 
        }

        // > DRAWARRAYSTRIANGLES
        if(curLine.substr(0,19) == "drawArraysTriangles"){
            // >FIX such that we can actually do more triangles!
            // > Use parse line into and extract first two  kMod values
            kMod = std::stoi(curLine.substr(20, 21)) ; // Offset
            kMod2 = std::stoi(curLine.substr(22, 23)) ; // Count
            // printf("Breakpoint 1 \n") ; //!!DEBUG
            // printf("kmod first : %d kmod2 count : %d \n ", kMod, kMod2) ;
            drawArraysTrianglesBasic(kMod, kMod2, curDS) ; 
            // printVecNest(curDS.posVecW) ;
            continue ;
        }

        // > DRAWELEMENTSTRIANGLES
        // printf("%s \n and length : %d \n ", curLine.substr(0,22).c_str(), (int)curLine.substr(0,22).length()) ;// debuggin!!
        if(curLine.substr(0,21) == "drawElementsTriangles"){
           
            intDataVector = parseNumberLineInt(2, 21, curLine) ;
            //printf("Testing data retrieval  \n") ; 
            // printVectorNestInt(intDataVector) ; 
            kMod  = intDataVector[0][0] ;
            kMod2 = intDataVector[0][1] ; 
            drawElementsTrianglesBasic(kMod, kMod2, curDS) ;
            continue ;
        }
        

        // > DRAWARRAYPOINTS
        if(curLine.substr(0,17) == "drawArraysPoints"){
            continue ;
        }
        
        continue ;

    }

    printf("Reached End Successfully \n") ;
    dataFile.close() ;
    // printVecNest(curDS.posVec) ;
    // printf("colors : \n") ; 
    // printVecNest(curDS.colorVec) ;
    curDS.saveImage() ;
    free(curDS.img) ;// > This should work
    return 0 ; 
}


