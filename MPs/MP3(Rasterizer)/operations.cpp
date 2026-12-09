#include "operations.h"
#include "parse.h"
#include <vector>


// > Debugging helpers - - - 

// > Vector Print Helper
void printVector(std::vector<double> vec){
    for(int i = 0 ; i < (int)vec.size() ; i ++){
        printf("Item : %.17g \n", vec[i] ) ; 
    }
    return ; 
}
// > Nested Print Helper
void printVectorNest(std::vector< std::vector<double> > vec){

    for(int i = 0 ; i < ((int)vec.size()) ; i ++){
        printf("vec ") ; 
        for(int j = 0 ; j < (int)(vec[i].size()) ; j++){
            printf("%f ", vec[i][j]) ; 
        }
        printf("\n") ; 
    }

}

// Vector int printerse
void printVectorInt(std::vector<int> vec){
    for(int i = 0 ; i < (int)vec.size() ; i ++){
        printf("Item : %d \n", vec[i] ) ; 
    }
    return ; 
}
// > Nested Print Helper
void printVectorNestInt(std::vector< std::vector<int> > vec){

    for(int i = 0 ; i < ((int)vec.size()) ; i ++){
        printf("vec ") ; 
        for(int j = 0 ; j < (int)vec[i].size() ; j++){
            printf("%d ", vec[i][j]) ; 
        }
        printf("\n") ; 
    }

}


void printSimpleVec(vecState state, bool pos, bool color, bool tex){
    if(pos){
            printf("pos \n") ; 
            printVector(state.pos) ;
    }

    if(color){
            printf("color \n") ; 
            printVector(state.color) ;

    }

    if(tex){
            printf("tex \n") ; 
            printVector(state.tex) ;
    }
}


// > Print points
void printSimpleVecs(std::vector<vecState> vec, bool pos, bool color, bool tex){
    for(int i = 0 ; i < (int)vec.size() ; i++ ){
        printf("Point %d \n", i) ;
        if(pos){
            printf("pos \n") ; 
            printVector(vec[i].pos) ;
        }
        if(color){
            printf("color \n") ; 
            printVector(vec[i].color) ;

        }
        if(tex){
            printf("tex \n") ; 
            printVector(vec[i].tex) ;

        }
        printf("----\nEND\n") ; 
    }
}



// -------------------------------------------
// -------------------------------------------
// -------------------------------------------
// > DRAW HELPER AND RASTERIZATION FUNCTIONS
// -------------------------------------------
// -------------------------------------------
// -------------------------------------------



// > Divide by W helper function
void divByWViewportBasic(dataState & state){

    // Divide positions by W

    // > Check if uniform and transform
    std::vector<std::vector<double>> txfmPos = state.posVec ;
    if(state.uniform){
        std::vector<double> tempPos = state.posVec[0] ; // > Size it correctly, will overwrite data
        for(int i = 0 ; i  < (int)state.posVec.size() ; i ++){ // > For each position vector
            // > Rework each posVec
            // > now, for each entry in the posvec, update to be transformed
            for(int j = 0 ; j < 4 ; j ++){ // > Loop over every entry in the posvec (doubles)
                tempPos[j] = state.posVec[i][0]*state.uniformMatrix[0][j] + 
                state.posVec[i][1]*state.uniformMatrix[1][j] + 
                state.posVec[i][2]*state.uniformMatrix[2][j] + 
                state.posVec[i][3]*state.uniformMatrix[3][j] ;

            }
            
            txfmPos[i]= tempPos ;
        }
     // state.uniform = false ; 
    }


    std::vector<double> curVec ;
    double curW ; 
    state.posVecW = txfmPos ; // > to get correct vector size
    for(int i = 0 ; i < (int)state.posVec.size() ; i ++){
        curW = txfmPos[i][3] ; 
        // printf("It : %d \n", i) ; //!!DEBUG
        state.posVecW[i][3] = 1 / curW ; 
        for(int j = 0 ; j < (int)state.posVec[i].size() -1 ; j ++){
            state.posVecW[i][j] = txfmPos[i][j] / curW ; 
        } // > I believe that this also divides our z coord by w
    }

    // Transform position coords to viewport (x,y) only 
    for(int i = 0 ; i < (int)state.posVec.size() ; i++){
            state.posVecW[i][0] = (state.posVecW[i][0] + 1) * state.wPix / 2 ;
            state.posVecW[i][1] = (state.posVecW[i][1] + 1) * state.hPix / 2 ;
            // DO NOT MESS UP THE DEPTH BUFFER !!!
    }
    // > if hyperbolic is on, need to div color and tex coords by w. 
    state.colorVecW = state.colorVec ; 
    state.texVecW = state.texVec ; 
    if(state.hyp){
       
        for(int i = 0 ; i < (int)state.colorVec.size() ; i  ++ ){
            curW = txfmPos[i][3] ;
            for(int j = 0 ; j < (int)state.colorVec[i].size(); j ++){
            state.colorVecW[i][j] = (int)state.colorVec[i][j] / curW ; 
            }    
        }
        // > Transform tex coords
        if(state.tex){
            
            for(int i = 0 ; i < (int)state.texVec.size() ; i ++){
                curW = txfmPos[i][3] ;
                for(int j = 0 ; j < (int)state.texVec[i].size() ; j ++){
                    state.texVecW[i][j] = state.texVec[i][j] / curW ; 
                }
            }
        }
    } 
    

   //  printf("reached end here \n") ; // Debug



    // printVectorNest(state.colorVecW) ;
    
}

 // > Frustum clipping Function -- I genuinely might abandon this, too architecturally heavy for 2 points
    void frustClip(dataState & state) {

        std::vector<std::vector<int>> newElem ; // > Create triangles
        std::vector<std::vector<double>> newPos ; // >Eventually replace pos, 
        std::vector<std::vector<double>> newCol ; // col, etc, with clipped versions

        
        // > Loop over all triangles
        if(state.elements){ // > Distinguish between elements
            // > IF this is element based
           

        } else{ // > Array based business

        }

        state.posVec = newPos ; 
        state.colorVec = newCol ;
        if(state.elements) 
        {state.elementVec = newElem ; 
        }
        return ; 
    }
    // > Abandonned ^^





// > Point operation functions (simple, no hyp, no texture)
vecState subVecs(vecState p2, vecState p1, bool tex, dataState& state){
    vecState retVec ;
    std::vector<double> newPos ; 
    std::vector<double> newCol ; 
    
    // > Populate Position
    newPos.push_back(p2.pos[0] - p1.pos[0]) ;
    newPos.push_back(p2.pos[1] - p1.pos[1]) ;
    // > Must interpolate z and w as well
    newPos.push_back(p2.pos[2] - p1.pos[2]) ;
    newPos.push_back(p2.pos[3] - p1.pos[3]) ;
    // > Populate Color
    newCol.push_back(p2.color[0] - p1.color[0]) ;
   
    newCol.push_back(p2.color[1] - p1.color[1]) ;

    newCol.push_back(p2.color[2] - p1.color[2]) ;
    if(state.color4){
        newCol.push_back(p2.color[3] - p1.color[3]) ;
    }
    

    

    retVec.pos = newPos ;
    retVec.color = newCol ; 

    return retVec ;
}

// > Point operation functions (simple, no hyp, no texture)
vecState addVecs(vecState p2, vecState p1, bool tex,  dataState& state){
    vecState retVec ;
    std::vector<double> newPos ; 
    std::vector<double> newCol ; 
    
    // > Populate Position
    newPos.push_back(p2.pos[0] + p1.pos[0]) ;
    newPos.push_back(p2.pos[1] + p1.pos[1]) ;
    // > Must interpolate z and w as well
    newPos.push_back(p2.pos[2] + p1.pos[2]) ;
    newPos.push_back(p2.pos[3] + p1.pos[3]) ;
    // > Populate Color
    newCol.push_back(p2.color[0] + p1.color[0]) ;

    newCol.push_back(p2.color[1] + p1.color[1]) ;

    newCol.push_back(p2.color[2] + p1.color[2]) ;

    if(state.color4){
        newCol.push_back(p2.color[3] + p1.color[3]) ;
    }
    
    

    retVec.pos = newPos ;
    retVec.color = newCol ; 

    return retVec ;
}

vecState scaleVec(vecState p1, double scale, bool inv,  dataState& state){
        vecState retVec ;
    std::vector<double> newPos ; 
    std::vector<double> newCol ; 
    
    if(!inv){
    // > Populate Position
    newPos.push_back(p1.pos[0] * scale) ;
    newPos.push_back(p1.pos[1] * scale) ;
    // > Must also do for z and w 
    newPos.push_back(p1.pos[2] * scale) ; // !! I think . .. 
    newPos.push_back(p1.pos[3] * scale) ;
    // > Populate Color
    newCol.push_back(p1.color[0] * scale) ;

    newCol.push_back(p1.color[1] * scale) ;

    newCol.push_back(p1.color[2] * scale) ;
    if(state.color4){
        newCol.push_back(p1.color[3] * scale) ;
    }
    } else{
        newPos.push_back(p1.pos[0] / scale) ;
        newPos.push_back(p1.pos[1] / scale) ;
        newPos.push_back(p1.pos[2] / scale) ;
        newPos.push_back(p1.pos[3] / scale) ;
    // > Populate Color
    newCol.push_back(p1.color[0] / scale) ;

    newCol.push_back(p1.color[1] / scale) ;

    newCol.push_back(p1.color[2] / scale) ;

     if(state.color4){
        newCol.push_back(p1.color[3] / scale) ;
    }
    
    }
    
    
    retVec.pos = newPos ;
    retVec.color = newCol ; 

    return retVec ;
}

// > Uniform matrix - - -
// > Basically mult all positions by uniform matrix