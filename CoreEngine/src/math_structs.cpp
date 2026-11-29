#include "math_structs.h"
#include<iostream>
#include<vector2.h>
#include<EngineContext.h>

/*Math G Methods*/

//return the Clamp value between a Min and Max
const float Math_G::Clamp(float val,float minimo,float maximo){
    if(val>maximo){
       val=maximo;
    }
    if(val<minimo){
        val=minimo;
    }
    return val;
}

//Return true if the String is Number
const bool Math_G::is_number(std::string val){
   bool res=true;
   if(val==""){
       res=false;
   }
   else{
       for(int i=0;i<val.length();i++){
           unsigned char c=val[i];
           if(c==' '){
              res=false;
              i=val.length();
           }
           else{
                if(c=='.' || c==','){
                    if(i==0 || i==val.length()-1){
                        res=false;
                        i=val.length();
                    }
                }
                else if(c=='-'){
                    if(i!=0){
                        res=false;
                        i=val.length();
                    }
                }
                else{
                    int code=(int)c;
                    if(code<48 || code>57){
                        res=false;
                        i=val.length();
                    }
                }
           }
       }
   }
   return res;
}

//Get Atan2 Value
const float Math_G::Atan2(float y_val,float x_val){
   return atan2(y_val,x_val);
}

//Get Acos
const float Math_G::Acos(float val){
   return acos(val);
}
//Get Asin
const float Math_G::Asin(float val){
   return asin(val);
}
//Get Cos
const float Math_G::Cos(float rad){
   return cos(rad);
}

//Get Sin
const float Math_G::Sin(float rad){
   return sin(rad);
}
//Convert to Radians
const float Math_G::to_rad(float angle){
    return angle/MATH_CONSTANTS::RADIANS;
}

//Convert to Degree
const float Math_G:: to_degree(float radians){
   return (radians*180)/MATH_CONSTANTS::PI_VAL;

}

//Get a Random value from a Seed
const int Math_G::get_random(int32_t mod,int32_t param1,int32_t param2,int32_t initial_seed){
   if(initial_seed==-1){
     int32_t rand_n=rand() % 100 + 1;
     initial_seed=rand_n;
   }
   int32_t val=(param1*initial_seed)+param2;
   while(val>mod){
      val=val%mod;
   }
   return val;
}

//Return the absolute Value
const float Math_G::Abs(float val){
   return abs(val);
}

//Return the Pow Value of a Number
const float Math_G::Pow(float pow_val,float number_val){
    return pow(pow_val,number_val);
}

//wrap an Angle between -PI and PI
const float Math_G::Wrap_Angle(float angl){
   angl=fmod(angl+MATH_CONSTANTS::PI_VAL,2.0f*MATH_CONSTANTS::PI_VAL);
   if(angl<0){
      angl+=2.0*MATH_CONSTANTS::PI_VAL;
   }
   return angl-MATH_CONSTANTS::PI_VAL;
}

//Wrap Accumulated Angle using as Reference Radians Accumulated and last Radian Received
const float Math_G::Wrap_AngleAccumulated(float new_radians,float last_radians,float Radians_accumulated){
   float res=Radians_accumulated;
   float delta_radians=new_radians-last_radians;
   if(delta_radians>MATH_CONSTANTS::PI_VAL){
        delta_radians-=2.0*MATH_CONSTANTS::PI_VAL;
   }
   else if(delta_radians<-MATH_CONSTANTS::PI_VAL){
        delta_radians+=2.0*MATH_CONSTANTS::PI_VAL;
   }
   res+=delta_radians;
   res=fmod(res,2.0*MATH_CONSTANTS::PI_VAL);

   return res;
}

//Return the Angle On Degree of Indicated Vector
const float Math_G::get_angle_fromVector(float x, float y){
    Vector2 vect=Vector2(x,y);
    vect=vect.normalize();
    float angl=Acos(vect.dot(Vector2(0,1)));
    angl=to_degree(angl);
    if(vect.x<0){
        angl=180+(180-angl);
    }
    return angl;
}

//Return the Vector with Smooth
const std::vector<float> Math_G::Smooth_Vector(float x_target,float y_target,float x_origin,float y_origin,float smooth_value){
   smooth_value=Clamp(smooth_value,0.0,1.0);
   float dif_x=(x_target-x_origin)*smooth_value;
   float dif_y=(y_target-y_origin)*smooth_value;
   float res_x=x_target-dif_x;
   float res_y=y_target-dif_y;
   std::vector<float>res={res_x,res_y};
   return res;
}

//Smooth a value
 const float Math_G::lerp_Value(float start_val,float end_val,float alpha){
    return start_val+((end_val-start_val)*alpha);
 }


 //Exposed Functions to lua

int Math_lua::lua_toDegree(lua_State* L){
    float val=(float)lua_tonumber(L,1);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::to_degree(val)));
    return 1;
}
int Math_lua::lua_toRadians(lua_State* L){
    float val=(float)lua_tonumber(L,1);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::to_rad(val)));
    return 1;
}
int Math_lua::lua_clamp(lua_State* L){
    float val=(float)lua_tonumber(L,1);
    float min_val=(float)lua_tonumber(L,2);
    float max_val=(float)lua_tonumber(L,3);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::Clamp(val,min_val,max_val)));
    return 1;
}
int Math_lua:: lua_customRandom(lua_State *L){
    int32_t mod=static_cast<int32_t>(lua_tointeger(L,1));
    int32_t param1=static_cast<int32_t>(lua_tointeger(L,2));
    int32_t param2=static_cast<int32_t>(lua_tointeger(L,3));
    int32_t initial_seed=static_cast<int32_t>(lua_tointeger(L,4));
    lua_pushinteger(L,static_cast<lua_Integer>(Math_G::get_random(mod,param1,param2,initial_seed)));
    return 1;
}
int Math_lua::lua_abs(lua_State* L){
    float val=(float)lua_tonumber(L,1);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::Abs(val)));
    return 1;
}
int Math_lua::lua_pow(lua_State* L){
    float val=(float)lua_tonumber(L,1);
    float pow_val=(float)lua_tonumber(L,2);

    lua_pushnumber(L,static_cast<lua_Number>(Math_G::Pow(val,pow_val)));
    return 1;
}
int Math_lua::lua_cos(lua_State* L){
    float val=(float)lua_tonumber(L,1);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::Cos(val)));
    return 1;
}
int Math_lua::lua_acos(lua_State* L){
    float val=(float)lua_tonumber(L,1);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::Acos(val)));
    return 1;
}
int Math_lua:: lua_sin(lua_State* L){
    float val=(float)lua_tonumber(L,1);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::Asin(val)));
    return 1;
}
int Math_lua:: lua_asin(lua_State* L){
    float val=(float)lua_tonumber(L,1);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::Asin(val)));
    return 1;
}
int Math_lua:: lua_atan2(lua_State* L){
    float x=(float)lua_tonumber(L,1);
    float y=(float)lua_tonumber(L,2);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::Atan2(x,y)));
    return 1;
}
int Math_lua:: lua_lerp(lua_State* L){
    float start_val=(float)lua_tonumber(L,1);
    float end_val=(float)lua_tonumber(L,2);
    float alpha=(float)lua_tonumber(L,3);
    lua_pushnumber(L,static_cast<lua_Number>(Math_G::lerp_Value(start_val,end_val,alpha)));
    return 1;
}
