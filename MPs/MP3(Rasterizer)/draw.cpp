#include "draw.h"
#include "parse.h"
#include "operations.h"
#include <algorithm>
#include <cstdlib>
#include <math.h> 
#include <vector>
#include <algorithm>


int debugIt = 0 ;
// > Helper Drawing Functions

double sRGBUntranslate(double c) {
    double ret ;
    if(c <= 0.04045){
        ret = c / 12.92 ;
    } else{
        ret = pow((c + 0.055) / 1.055, 2.4) ;
    }
    return ret ;
}

vecState blendFunc(dataState& state, vecState pt){
    vecState retPt = pt ; 
    int x_pix = (int)std::round(pt.pos[0]) ;
    int y_pix = (int)std::round(pt.pos[1]) ;
    // > Desination colors
    double dR = sRGBUntranslate((*state.img)[y_pix][x_pix].red / 255.0); // > Doesn't quite work
    double dG = sRGBUntranslate((*state.img)[y_pix][x_pix].green / 255.0) ;
    double dB = sRGBUntranslate((*state.img)[y_pix][x_pix].blue / 255.0) ;
    double da = (*state.img)[y_pix][x_pix].alpha / 255.0 ;
    // > Source Colors
    double sR = pt.color[0] ;
    double sG = pt.color[1] ;
    double sB = pt.color[2] ;
    double sa = pt.color[3] ;
    // > Reassign colors
    retPt.color[3] = sa + da*(1- sa) ;
    retPt.color[0] = sa / retPt.color[3] * sR + (1-sa) * da / retPt.color[3] * dR ; 
    retPt.color[1] = sa / retPt.color[3] * sG + (1-sa) * da / retPt.color[3] * dG ;  
    retPt.color[2] = sa / retPt.color[3] * sB + (1-sa) * da / retPt.color[3] * dB ; 
  



    return retPt ; 
}

vecState sRGBTranslate(vecState curPt) {
    vecState retPt = curPt; 

    for(int i = 0 ; i < 3 ;  i ++ ){
        if(retPt.color[i] <= 0.0031308){
            retPt.color[i] = retPt.color[i] * 12.92 ; 
        } else{
            retPt.color[i] = 1.055 * pow(retPt.color[i], 1/2.4) - 0.055 ; 
        }  
    }
    return retPt ; 
}


void colorPixelBasic(dataState & state, vecState curPt){
    // > Bounds checking (as noted within the docs)
    int x_pix = (int)std::round(curPt.pos[0]) ;
    int y_pix = (int)std::round(curPt.pos[1]) ;

    double curDepth = curPt.pos[2] ; // > Check depth buffer
    // > Check depth buffer :
    if(state.depth){ // if using depth buffer
        if(curDepth <= state.depthBuffer[x_pix][y_pix]){ // > If shallower, draw it, edit depth buffer
            state.depthBuffer[x_pix][y_pix] = curDepth ; // > update depth buffer to have new nearest
            goto drawColorPixelBasic ;

        } else{
            return ; 
        }

    }
 
    drawColorPixelBasic: 
    if((x_pix < 0) || (y_pix < 0) || (x_pix >= (state.wPix)) || (y_pix >= (state.hPix))){
        // > Dont draw if out of bounds
        return ; 
    }


     if(state.hyp){
        for(int i = 0 ; i < curPt.color.size() ; i ++ ){
            curPt.color[i] = curPt.color[i] / curPt.pos[3] ; //  >divide 
           // printf(" 1 / w val : %f \n ", curPt.pos[3]) ;
            //curPt.color[i] = curPt.color[i] ; // > debug
        }

        if(state.tex){ // Do the tex transform
            
        }
    }


     if(state.sRGB){
        // > Update curPt colors
        curPt = sRGBTranslate(curPt) ; 
    }


        // > Populate vectors
        (*state.img)[y_pix][x_pix].red = (int)255*curPt.color[0] ;
        (*state.img)[y_pix][x_pix].green = (int)255*curPt.color[1] ;
        (*state.img)[y_pix][x_pix].blue = (int)255*curPt.color[2] ;
        if(state.colorSize == 4){
            (*state.img)[y_pix][x_pix].alpha = (int)255*curPt.color[3] ;
        } else{
            (*state.img)[y_pix][x_pix].alpha = 255 ;
        }
        // printf("Pixel Color : \n") ;
        // printVector(curPt.color) ;
}




void colorPixelAlpha(dataState & state, vecState curPt){
    // > Bounds checking (as noted within the docs)
    int x_pix = (int)std::round(curPt.pos[0]) ;
    int y_pix = (int)std::round(curPt.pos[1]) ;

    // double curDepth = curPt.pos[2] ; // > Check depth buffer
    // // > Check depth buffer :
    // if(state.depth){ // if using depth buffer
    //     if(curDepth <= state.depthBuffer[x_pix][y_pix]){ // > If shallower, draw it, edit depth buffer
    //         state.depthBuffer[x_pix][y_pix] = curDepth ; // > update depth buffer to have new nearest
    //         goto drawColorPixelBasic ;

    //     } else{
    //         return ; 
    //     }

    // } // > No depth buffer for blending, use blendfunc
 
    drawColorPixelBasic: 
    if((x_pix < 0) || (y_pix < 0) || (x_pix >= (state.wPix)) || (y_pix >= (state.hPix))){
        // > Dont draw if out of bounds
        return ; 
    }


     if(state.hyp){ // > Undo hyperbolic transform
        for(int i = 0 ; i < curPt.color.size() ; i ++ ){
            curPt.color[i] = curPt.color[i] / curPt.pos[3] ; //  >divide 
           // printf(" 1 / w val : %f \n ", curPt.pos[3]) ;
            //curPt.color[i] = curPt.color[i] ; // > debug
        }
    }


    // > BlendColors
    curPt = blendFunc(state, curPt) ;
    // > Do sRGBTranslate after blend
     if(state.sRGB){
        // > Update curPt colors
        curPt = sRGBTranslate(curPt) ; 
    }


        // > Populate vectors
        (*state.img)[y_pix][x_pix].red = (int)255*curPt.color[0] ;
        (*state.img)[y_pix][x_pix].green = (int)255*curPt.color[1] ;
        (*state.img)[y_pix][x_pix].blue = (int)255*curPt.color[2] ;
        if(state.colorSize == 4){
            (*state.img)[y_pix][x_pix].alpha = (int)255*curPt.color[3] ;
        } else{
            (*state.img)[y_pix][x_pix].alpha = 255 ;
        }
        // printf("Pixel Color : \n") ;
        // printVector(curPt.color) ;
}

void DDABasicOverX(dataState & state, vecState a_point, vecState b_point){

    // Declare vectors for interpolation over x - - -
    vecState delta_x_vec ;
    vecState s_x_vec ; 
    double e_x_scalar ;
    vecState o_x_vec ;
    vecState p_x_point ;


    // Find first potential point - - -
    delta_x_vec = subVecs(b_point, a_point, false, state) ;
    s_x_vec = scaleVec(delta_x_vec, delta_x_vec.pos[0], true, state) ;
    //printf("s_x_vec check \n") ; // DEBUG
    //printSimpleVec(s_x_vec, true, false, false) ;
    e_x_scalar = std::ceil(a_point.pos[0]) - a_point.pos[0] ;
    o_x_vec = scaleVec(s_x_vec, e_x_scalar, false, state) ;
    p_x_point = addVecs(a_point, o_x_vec, false, state) ; 



    while(p_x_point.pos[0] < b_point.pos[0]){
        // Color 
        if(!state.color4){ // > Surely this can't be that computationally bad
            colorPixelBasic(state, p_x_point) ;
        } else{
            colorPixelAlpha(state, p_x_point) ; 
        }
        
        
        // Update p_x_point vector
        p_x_point = addVecs(p_x_point, s_x_vec, false, state) ;

    }


}

// Scanline Helper - find top bottom middle vectors
// > Returns first top, then bottom then middle
std::vector<vecState> findTMB(const dataState & state, int offset){

    // printf("Entered findTBM with offset: %d \n", offset) ; // > DEBUG
    // printf(" FIND TMB ENTERED \n") ; // > DEBUG

    std::vector<vecState> retVec ; 
    
    
    // > Init vecs
    vecState t_vec ; 
    t_vec.populateSimple(offset, state) ;

    vecState b_vec ; 
    b_vec.populateSimple(offset + 1, state) ; 

    vecState m_vec ; 
    m_vec.populateSimple(offset + 2, state) ;


    vecState temp_vec ;
    
    if(t_vec.pos[1] < m_vec.pos[1]){
        //swap if m_vec bigger
        temp_vec = t_vec ;
        t_vec = m_vec ;
        m_vec = temp_vec ;
    }
    if(t_vec.pos[1] < b_vec.pos[1]){
        //swao uf b vec larger
        temp_vec = t_vec ;
        t_vec = b_vec ;
        b_vec = temp_vec ;
    }
    // > top vector is in correct spot, only need to swap medium and bottom
    // > Honestly might not even need this last swap but Im tired and dont want to figure it out
    if(b_vec.pos[1] > m_vec.pos[1]){
        temp_vec = b_vec ;
        b_vec = m_vec ;
        m_vec = temp_vec ; 
    }
   
    retVec.push_back(t_vec) ; retVec.push_back(m_vec) ; retVec.push_back(b_vec) ;
    //  printf("sorttest \n") ; // !!DEBUG
    
    
  
    std::reverse(retVec.begin(), retVec.end()) ;
   
    return retVec ; 
}

std::vector<vecState> findTMBElements(const dataState & state, std::vector<int> triangle){
    // > TMB for top, middle bottom
    // printf("Entered findTBM with offset: %d \n", offset) ; // > DEBUG
    // printf(" FIND TMB ENTERED \n") ; // > DEBUG

    std::vector<vecState> retVec ; 
    
    
    // > Init vecs
    vecState t_vec ; 
    t_vec.populateSimple(triangle[0], state) ;

    vecState b_vec ; 
    b_vec.populateSimple(triangle[1], state) ; 

    vecState m_vec ; 
    m_vec.populateSimple(triangle[2], state) ;


    vecState temp_vec ;
    
    if(t_vec.pos[1] < m_vec.pos[1]){
        //swap if m_vec bigger
        temp_vec = t_vec ;
        t_vec = m_vec ;
        m_vec = temp_vec ;
    }
    if(t_vec.pos[1] < b_vec.pos[1]){
        //swao uf b vec larger
        temp_vec = t_vec ;
        t_vec = b_vec ;
        b_vec = temp_vec ;
    }
    // > top vector is in correct spot, only need to swap medium and bottom
    // > Honestly might not even need this last swap but Im tired and dont want to figure it out
    if(b_vec.pos[1] > m_vec.pos[1]){
        temp_vec = b_vec ;
        b_vec = m_vec ;
        m_vec = temp_vec ; 
    }
   
    retVec.push_back(t_vec) ; retVec.push_back(m_vec) ; retVec.push_back(b_vec) ;
    //  printf("sorttest \n") ; // !!DEBUG
    
    
  
    std::reverse(retVec.begin(), retVec.end()) ;
   
    return retVec ; 
}



// > No alpha channel, no color / texture interpolation
void scanLineBasic(dataState & state, int first, bool elementFlag, std::vector<int> triangle){



        // > sort vectors
         std::vector<vecState> TMB ; 
        if(!elementFlag){
            TMB = findTMB(state, first) ;
        } else{
            TMB = findTMBElements(state, triangle) ;
        }
        // printSimpleVecs(TMB, true, false, false) ; // debug!!
       


        // > Set up line from t to b
        // - - - - - - - - - - - - -
        vecState delta_tb_vec = subVecs(TMB[2], TMB[0], false, state) ;
        vecState s_tb_vec = scaleVec(delta_tb_vec, delta_tb_vec.pos[1], true, state) ; 
        //printf("s_tb_vec check \n") ; // DEBUG
        //printSimpleVec(s_tb_vec, true, false, false) ;
        double e_tb_scalar = std::ceil(TMB[0].pos[1]) - TMB[0].pos[1];
        vecState o_tb_vec = scaleVec(s_tb_vec, e_tb_scalar, false, state) ;
        vecState p_tb_point = addVecs(TMB[0], o_tb_vec, false, state) ;

        // printf("P vec\n") ; // DEBUG
        // printSimpleVec(s_tb_vec, true, false, false) ;

        // > Set up line from t to m
        vecState delta_tm_vec = subVecs(TMB[1], TMB[0], false, state) ;
        vecState s_tm_vec = scaleVec(delta_tm_vec, delta_tm_vec.pos[1], true, state) ;
        double e_tm_scalar = std::ceil(TMB[0].pos[1]) - TMB[0].pos[1] ;
        vecState o_tm_vec = scaleVec(s_tm_vec, e_tm_scalar, false, state) ;
        vecState p_tm_point = addVecs(TMB[0], o_tm_vec, false, state) ;


        // Set up a and b vectors for in x iteration
        vecState a_point = p_tm_point ; 
        vecState b_point = p_tb_point ;



        while(p_tm_point.pos[1] < TMB[1].pos[1]){ // While p[y] < m[y]
            if(p_tm_point.pos[0] == p_tb_point.pos[0]){ // > If x values are the same
                //continue  ; //!!
            }
            if(a_point.pos[0] > b_point.pos[0]){ // > Swap
                a_point = p_tb_point ;
                b_point = p_tm_point ;
            }

            DDABasicOverX(state, a_point, b_point) ;
            // > Update edge points
            p_tb_point = addVecs(p_tb_point, s_tb_vec, false, state) ;
            p_tm_point = addVecs(p_tm_point, s_tm_vec, false, state) ;
            
            // > Update a and b vectors
            a_point = p_tm_point ; 
            b_point = p_tb_point ;    
            
        }

        // > Set up line from t to m
        vecState delta_mb_vec = subVecs(TMB[2], TMB[1], false, state) ;
        vecState s_mb_vec = scaleVec(delta_mb_vec, delta_mb_vec.pos[1], true, state) ;
        double e_mb_scalar = std::ceil(TMB[1].pos[1]) - TMB[1].pos[1] ;
        vecState o_mb_vec = scaleVec(s_mb_vec, e_mb_scalar, false, state) ;
        vecState p_mb_point = addVecs(TMB[1], o_mb_vec, false, state) ;

        // > Reset a and b points
        a_point = p_mb_point ; // new, middle to bottom point
        b_point = p_tb_point ; // old, top to bottom, 



        while(p_mb_point.pos[1] < TMB[2].pos[1]){ // > While p[y] < b[y]
            
            if(p_mb_point.pos[0] == p_tb_point.pos[0]){ // > If x values are the same
            // continue ;
            }
            if(a_point.pos[0] > b_point.pos[0]){ // > Swap based on x values
                a_point = p_tb_point ;
                b_point = p_mb_point ;
            }
            
            // > Draw point in X
            DDABasicOverX(state, a_point, b_point) ;
            
            p_tb_point = addVecs(p_tb_point, s_tb_vec, false, state) ;
            p_mb_point = addVecs(p_mb_point, s_mb_vec, false, state) ;
            
            a_point = p_mb_point ; 
            b_point = p_tb_point ;

            }

    return ;
    }


// > Main Function - -- 
int drawArraysTrianglesBasic(int first, int count, dataState & state){
    std::vector<int> triangle ;
    // if(state.frustum){
    //     frustClip(state) ;

    // }
   
    divByWViewportBasic(state) ;
    for(int i = 0 ; i < (count / 3) ; i ++){
        scanLineBasic(state, first + i * 3, false, triangle ) ; 
    }
    // scanLineBasic(state, first) ; 
    return 0 ; 
}

int drawElementsTrianglesBasic(int count, int offset, dataState & state){
   
//    if(state.frustum){
//         frustClip(state) ;
//    }
   
   divByWViewportBasic(state) ; 
   // > Ok now I am pretty sure we need to use the elements buffer to index into our positions buffer
    for(int i = 0 ; i < count / 3 ; i ++ ){
       // printf("Triangle : \n") ; // debugging!!
       // printVectorInt(state.elementVec[offset + i]) ; 
        scanLineBasic(state, 0, true, state.elementVec[offset/3 + i]) ; 
    }
    return  0 ; 
}