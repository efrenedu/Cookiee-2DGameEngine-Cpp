#include "Physics.h"
#include "Timer.h"
#include "Component.h"
#include "hash_support.h"
#include<iostream>
#include<Converter.h>
#include<math_structs.h>
#include<EngineContext.h>

//Physic Material System Methods

//Clear Physic Material System
void Physic_Material_System::free_system(){
   list_materials.clear();
}

//Reserve Memory for the list of materials
void Physic_Material_System::reserve_memory(uint8_t count_materials){
   list_materials.reserve(count_materials);
}

//Register a Physic Material On the System
void Physic_Material_System::register_material(float e_friction,float d_friction,float retitut,uint32_t hash_name){
   Physic_Material_Data data;
   data.dinamic_friction=d_friction;
   data.friction=e_friction;
   data.restitution=retitut;
   data.hash_name=hash_name;
   list_materials.push_back(data);

}

//Get the Id of Physic Materual with a verification of String Hash
int8_t Physic_Material_System::get_material_id(uint32_t hash_name){
  for(uint8_t i=0;i<list_materials.size();i++){
      Physic_Material_Data temp_mat=list_materials[i];
      if(temp_mat.hash_name==hash_name){
          return i;
      }
  }
  return -1;
}

//Get the Physic Material by Id
Physic_Material_Data* Physic_Material_System::get_material(int8_t id){
    if(id<0 || id>=list_materials.size()){
          return NULL;
    }
    return &list_materials[id];
}

//Collider System Methods

//Reserve Memory for the Colliders
void Collider_System::reserve_memory(uint16_t count_colliders,uint16_t count_entitites,uint16_t fillval){
    list_colliders.reserve(count_colliders);
    EntitytoDense.assign(count_entitites,fillval);
}

//Free Collider System
void Collider_System::free_system(){
   list_colliders.clear();
   EntitytoDense.clear();
}

//Register a Collider
void Collider_System::register_collider(uint16_t id,uint8_t mat_id,bool trigger, uint16_t mask_col,uint16_t bits,uint8_t fig_t,float radius, float w,float h,float offsetX,float offsetY,float padding,std::vector<Vertex_Polygon> vertex_list,std::vector<fixture_Data> add_fixtures){
   Collider_Data collider;
   collider.material_id=mat_id;
   collider.vertexs=vertex_list;
   collider.collider_mask=mask_col;
   collider.category_bits=bits;
   collider.is_trigger=trigger;
   collider.offset_x=offsetX;
   collider.offset_y=offsetY;
   collider.padding=padding;
   collider.Additional_fixtures=add_fixtures;
   switch(fig_t){
      case FIGURE_TYPE::FIGURE_CIRCLE:{
         collider.shape.circle.radius=radius;
         break;
      }
      case FIGURE_TYPE::FIGURE_SQUARE:{
         collider.shape.box.height=h;
         collider.shape.box.width=w;
         break;
      }
      case FIGURE_TYPE::FIGURE_POLYGON:{
          collider.shape.box.height=h;
          collider.shape.box.width=w;
          break;
      }

      default:{
         break;
      }
   }
   collider.collider_type=fig_t;
   uint16_t next_id=list_colliders.size();
   EntitytoDense[id]=next_id;
   list_colliders.push_back(collider);
}

//get the collider
Collider_Data* Collider_System::get_collider(uint16_t id){
   if(id>=EntitytoDense.size()){
      return NULL;
   }
   if(EntitytoDense[id]>=list_colliders.size()){
      return NULL;
   }
   return &list_colliders[EntitytoDense[id]];
}

//Change Material
void Collider_System::set_material(uint16_t id,uint8_t mat_id){
   Collider_Data* target=get_collider(id);
   if(target==NULL){
      return;
   }
   Physic_Material_Data* mat=EngineContext::get().get_physic_mat_sys().get_material(mat_id);
   if(mat==NULL){
      return;
   }
   target->material_id=mat_id;
}

//Get Extents of Collider
std::vector<float> Collider_System::get_collider_extents(uint16_t id){
   std::vector<float> res={0,0};
   Collider_Data* col=get_collider(id);
   if(col==NULL){
      return res;
   }
   if(col->collider_type==FIGURE_CIRCLE){
      res[0]=col->shape.circle.radius;
      res[1]=col->shape.circle.radius;
   }
   else{
      res[0]=col->shape.box.width*0.5;
      res[1]=col->shape.box.height*0.5;
   }
   return res;
}

//Set Mask of Collider
void Collider_System::change_collider_Mask(uint16_t id,uint8_t target_fixture,uint16_t next_mask){
   Collider_Data* col=get_collider(id);
   if(col==NULL){
       return;
   }
   if(target_fixture==0){
      col->collider_mask=next_mask;
      return;
   }
   uint8_t fixture_index=target_fixture-1;
   if(fixture_index>=col->Additional_fixtures.size()){
       return;
   }
   col->Additional_fixtures[fixture_index].mask_fixture=next_mask;
}

//Change Trigger Value
void Collider_System::set_trigger(uint16_t id,uint8_t target_fixture,bool val){
   Collider_Data* col=get_collider(id);
   if(col==NULL){
       return;
   }
   if(target_fixture==0){
      col->is_trigger=val;
      return;
   }
   uint8_t fixture_index=target_fixture-1;
   if(fixture_index>=col->Additional_fixtures.size()){
       return;
   }
   col->Additional_fixtures[fixture_index].is_sensor=val;
}

//Get Trigger Value of Collider
bool Collider_System::is_trigger(uint16_t id,uint8_t fixture_id){
   Collider_Data* col=get_collider(id);
   if(col==NULL){
       return false;
   }
   if(fixture_id==0){
      return col->is_trigger;
   }
   uint8_t fixture_index=fixture_id-1;
   if(fixture_index>=col->Additional_fixtures.size()){
       return false;
   }
  return col->Additional_fixtures[fixture_id].is_sensor;
}


//Exposed Functions to Lua
int Collider_System::lua_setMaterial(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   uint8_t id_mat=static_cast<uint8_t>(lua_tointeger(L,2));
   EngineContext::get().get_scene().get_collider_sys()->set_material(id,id_mat);
   return 0;
}
int Collider_System::lua_getColliderExtents(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   std::vector<float> extents=EngineContext::get().get_scene().get_collider_sys()->get_collider_extents(id);
   lua_pushnumber(L,static_cast<lua_Number>(extents[0]));
   lua_pushnumber(L,static_cast<lua_Number>(extents[1]));
   return 2;
}

int Collider_System::lua_change_collider_Mask(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   uint8_t id_fixture=static_cast<uint8_t>(lua_tointeger(L,2));
   uint16_t next_mask=static_cast<uint16_t>(lua_tointeger(L,3));
   EngineContext::get().get_scene().get_collider_sys()->change_collider_Mask(id,id_fixture,next_mask);
   return 0;

}

int Collider_System::lua_set_Trigger(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   uint8_t id_fixture=static_cast<uint8_t>(lua_tointeger(L,2));
   bool val=(bool)lua_toboolean(L,3);
   EngineContext::get().get_scene().get_collider_sys()->set_trigger(id,id_fixture,val);
   return 0;
}
int Collider_System::lua_is_trigger(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   uint8_t id_fixture=static_cast<uint8_t>(lua_tointeger(L,2));
   bool val=EngineContext::get().get_scene().get_collider_sys()->is_trigger(id,id_fixture);
   lua_pushboolean(L,val);
   return 1;
}

//Joint System Methods

//Reserve Memory for the System
void Joint_System::reserve_memory(uint16_t count_joint,uint16_t count_entities,uint16_t fillval){
     EntityJoint_Data default_val;
     default_val.DistanceJoint_Index=fillval;
     default_val.mask_joint=JointFlag_None;
     default_val.PrismaticJoint_Index=fillval;
     default_val.PulleyJoint_Index=fillval;
     default_val.RevoluteJoint_Index=fillval;
     default_val.WeldJoint_Index=fillval;
     EntitytoDense.assign(count_entities,default_val);

     distance_joint_list.reserve(count_joint);
     revolute_joint_list.reserve(count_joint);
     prismatic_joint_list.reserve(count_joint);
     weld_joint_list.reserve(count_joint);
     pulley_joint_list.reserve(count_joint);
}

//clear the joint system
void Joint_System::free_system(){
   pulley_joint_list.clear();
   prismatic_joint_list.clear();
   distance_joint_list.clear();
   revolute_joint_list.clear();
   weld_joint_list.clear();
   EntitytoDense.clear();
}

//Destroy the Target Joint
void Joint_System::destroy_joint(b2Joint* jointptr){
  if(jointptr==nullptr){
     return;
  }

  EngineContext::get().get_physic_engine().request_destroy_joint(jointptr);
}

//Register a Distance Joint
void Joint_System::register_distance_joint(uint16_t id,uint16_t entityB,bool removeOn_build,bool collide_connect,float min_dist,float max_dist,float stiff,float damp,float anchorA_x,float anchorA_y,float anchorB_x,float anchorB_y){
   Distance_Join_Data joint;
   joint.header.collide_connect=collide_connect;
   joint.damping=damp;
   joint.stiffness=stiff;
   joint.maxdistance=max_dist;
   joint.mindistance=min_dist;
   joint.header.entityA=id;
   joint.header.entityB=entityB;
   joint.anchorA_x=anchorA_x;
   joint.anchorA_y=anchorA_y;
   joint.anchorB_x=anchorB_x;
   joint.anchorB_y=anchorB_y;
   joint.header.removeOnBuild=removeOn_build;
   uint16_t next_joint=distance_joint_list.size();
   EntitytoDense[id].DistanceJoint_Index=next_joint;
   EntitytoDense[id].mask_joint|=(1U<<JointFlag_Distance);
   distance_joint_list.push_back(joint);
}

//Register a Prismatic Joint
void Joint_System::register_prismatic_joint(uint16_t id,uint16_t entityB,bool removeOn_build,bool collide_connect, float axis_x,float axis_y,float angle_ref,float lower_translation,float upper_translation,float motor_spd,float max_motor_Force,bool use_motor,bool use_limits){

   Prismatic_Join_Data joint;
   joint.axisX=axis_x;
   joint.axisY=axis_y;
   joint.angle=angle_ref;
   joint.enableLimits=use_limits;
   joint.enableMotor=use_motor;
   joint.lowerTranslation=lower_translation;
   joint.upperTranslation=upper_translation;
   joint.maxMotorForce=max_motor_Force;
   joint.motorSpeed=motor_spd;
   joint.header.entityA=id;
   joint.header.entityB=entityB;
   joint.header.removeOnBuild=removeOn_build;
   joint.header.collide_connect=collide_connect;
   uint16_t next_joint=prismatic_joint_list.size();
   EntitytoDense[id].PrismaticJoint_Index=next_joint;
   EntitytoDense[id].mask_joint|=(1U<<JointFlag_Prismatic);
   prismatic_joint_list.push_back(joint);
}

//Register a Revolute Joint
void Joint_System::register_revolute_joint(uint16_t id,uint16_t entityB,bool removeOn_build,bool collide_connect,float ref_angle,float lower_angle,float upper_angle,float motor_spd,float max_motor_torque,bool use_motor,bool use_limits){
   Revolute_Join_Data joint;
   joint.ref_angle=ref_angle;
   joint.enableLimits=use_limits;
   joint.enableMotor=use_motor;
   joint.lowerAngle=lower_angle;
   joint.upperAngle=upper_angle;
   joint.maxMotorTorque=max_motor_torque;
   joint.motorSpeed=motor_spd;
   joint.header.entityA=id;
   joint.header.entityB=entityB;
   joint.header.removeOnBuild=removeOn_build;
   joint.header.collide_connect=collide_connect;
   uint16_t next_joint=revolute_joint_list.size();
   EntitytoDense[id].RevoluteJoint_Index=next_joint;
   EntitytoDense[id].mask_joint|=(1U<<JointFlag_Revolute);
   revolute_joint_list.push_back(joint);
}

//Register a Weld Joint
void Joint_System::register_weld_joint(uint16_t id,uint16_t entitiB,bool removeOn_build,bool collide_connect,float stiffnes,float damp,float ref_angle){
   Weld_Join_Data joint;
   joint.header.entityA=id;
   joint.header.entityB=entitiB;
   joint.header.removeOnBuild=removeOn_build;
   joint.header.collide_connect=collide_connect;
   joint.stiffnes=stiffnes;
   joint.damping=damp;
   joint.ref_angle=ref_angle;
   uint16_t next_joint=weld_joint_list.size();
   EntitytoDense[id].WeldJoint_Index=next_joint;
   EntitytoDense[id].mask_joint|=(1U<<JointFlag_Weld);
   weld_joint_list.push_back(joint);
}

//Register a Pulley Joint
void Joint_System::register_pulley_joint(uint16_t id,uint16_t entityB,bool removeOn_build,bool collide_connect,float ratio_value,float groundA_OffsetX,float groundA_offsetY,float groundB_OffsetX,float groundB_offsetY){
   Pulley_Join_Data joint;
   joint.header.entityA=id;
   joint.header.entityB=entityB;
   joint.header.removeOnBuild=removeOn_build;
   joint.groundA_OffsetY=groundA_offsetY;
   joint.groundA_OffsetX=groundA_OffsetX;
   joint.groundB_OffsetY=groundB_offsetY;
   joint.groundB_OffsetX=groundB_OffsetX;
   joint.ratio_value=ratio_value;
   joint.header.collide_connect=collide_connect;
   uint16_t next_joint=pulley_joint_list.size();
   EntitytoDense[id].PulleyJoint_Index=next_joint;
   EntitytoDense[id].mask_joint|=(1U<<JointFlag_Pulley);
   pulley_joint_list.push_back(joint);
}

Distance_Join_Data* Joint_System::get_distance_joint(uint16_t id){
  if((EntitytoDense[id].mask_joint &(1U <<JointFlag_Distance))!=0){
     return &distance_joint_list[EntitytoDense[id].DistanceJoint_Index];
  }
  return NULL;
}

//Unregister a Joint
void Joint_System::unregister_joint(uint16_t id,uint8_t joint_type,int8_t& countTarget_joints,bool requiere_destroy_joint){
   if(id>=EntitytoDense.size()){
      return;
   }

   Joint_Flags flag=static_cast<Joint_Flags>(joint_type);
   switch(flag){
     case JointFlag_Distance:{
         if((EntitytoDense[id].mask_joint & (1U<<joint_type))!=0){
            uint16_t index=EntitytoDense[id].DistanceJoint_Index;
            if(index>=distance_joint_list.size()){
                 return;
            }
            if(requiere_destroy_joint){
               destroy_joint(distance_joint_list[index].header.b2jointPtr);
            }
            if(index!=distance_joint_list.size()-1){
                distance_joint_list[index]=std::move(distance_joint_list.back());
            }
            distance_joint_list.pop_back();
            EntitytoDense[id].DistanceJoint_Index=0xFFFF;
            EntitytoDense[id].mask_joint&=~(1U<<JointFlag_Distance);
         }
         break;
     }
     case JointFlag_Revolute:{
         if((EntitytoDense[id].mask_joint & (1U<<joint_type))!=0){
            uint16_t index=EntitytoDense[id].RevoluteJoint_Index;
            if(index>=revolute_joint_list.size()){
                 return;
            }
            if(requiere_destroy_joint){
                 destroy_joint(revolute_joint_list[index].header.b2jointPtr);
            }
            if(index!=revolute_joint_list.size()-1){
                revolute_joint_list[index]=std::move(revolute_joint_list.back());
            }
            revolute_joint_list.pop_back();
            EntitytoDense[id].RevoluteJoint_Index=0xFFFF;
            EntitytoDense[id].mask_joint&=~(1U<<JointFlag_Revolute);

         }
         break;
     }
     case JointFlag_Prismatic:{
         if((EntitytoDense[id].mask_joint & (1U<<joint_type))!=0){
            uint16_t index=EntitytoDense[id].PrismaticJoint_Index;
            if(index>=prismatic_joint_list.size()){
                 return;
            }
            if(requiere_destroy_joint){
               destroy_joint(prismatic_joint_list[index].header.b2jointPtr);
            }
            if(index!=prismatic_joint_list.size()-1){
                prismatic_joint_list[index]=std::move(prismatic_joint_list.back());
            }
            prismatic_joint_list.pop_back();
            EntitytoDense[id].PrismaticJoint_Index=0xFFFF;
            EntitytoDense[id].mask_joint&=~(1U<<JointFlag_Prismatic);

         }
         break;
     }
     case JointFlag_Weld:{
         if((EntitytoDense[id].mask_joint & (1U<<joint_type))!=0){
            uint16_t index=EntitytoDense[id].WeldJoint_Index;
            if(index>=weld_joint_list.size()){
                 return;
            }
            if(requiere_destroy_joint){
                destroy_joint(weld_joint_list[index].header.b2jointPtr);
            }
            if(index!=weld_joint_list.size()-1){
                weld_joint_list[index]=std::move(weld_joint_list.back());
            }
            weld_joint_list.pop_back();
            EntitytoDense[id].WeldJoint_Index=0xFFFF;
            EntitytoDense[id].mask_joint&=~(1U<<JointFlag_Weld);

         }
         break;
     }
     case JointFlag_Pulley:{
         if((EntitytoDense[id].mask_joint & (1U<<joint_type))!=0){
            uint16_t index=EntitytoDense[id].PulleyJoint_Index;
            if(index>=pulley_joint_list.size()){
                 return;
            }
            if(requiere_destroy_joint){
               destroy_joint(pulley_joint_list[index].header.b2jointPtr);
            }
            if(index!=pulley_joint_list.size()-1){
                pulley_joint_list[index]=std::move(pulley_joint_list.back());
            }
            pulley_joint_list.pop_back();
            EntitytoDense[id].PulleyJoint_Index=0xFFFF;
            EntitytoDense[id].mask_joint&=~(1U<<JointFlag_Pulley);

         }
         break;
     }
     default:break;
   }
   //Revision Over How Many Joints are Left
   uint8_t temp_mask=EntitytoDense[id].mask_joint;
   for(uint8_t i=0;i<JointFlag_count;i++){
      if((temp_mask & (1U<<i))!=0){
          countTarget_joints+=1;
      }
   }

}
Revolute_Join_Data* Joint_System::get_revolute_joint(uint16_t id){
  if((EntitytoDense[id].mask_joint & (1U<<JointFlag_Revolute))!=0){
     return &revolute_joint_list[EntitytoDense[id].RevoluteJoint_Index];
  }
  return NULL;
}
Prismatic_Join_Data* Joint_System::get_prismatic_joint(uint16_t id){
  if((EntitytoDense[id].mask_joint & (1U<<JointFlag_Prismatic))!=0){
     return &prismatic_joint_list[EntitytoDense[id].PrismaticJoint_Index];
  }
  return NULL;
}
Weld_Join_Data* Joint_System::get_weld_joint(uint16_t id){
   if((EntitytoDense[id].mask_joint & (1U<<JointFlag_Weld))!=0){
     return &weld_joint_list[EntitytoDense[id].WeldJoint_Index];
  }
  return NULL;
}
Pulley_Join_Data* Joint_System::get_pulley_joint(uint16_t id){
   if((EntitytoDense[id].mask_joint & (1U<<JointFlag_Pulley))!=0){
     return &pulley_joint_list[EntitytoDense[id].PulleyJoint_Index];
  }
  return NULL;
}

//RigidBody System Methods

//Reserve Memory for RigidBodies
void RigidBody_System::reserve_memory(uint16_t count_bodies,uint16_t count_entities,uint16_t fillval){
    EntitytoDense.assign(count_entities,fillval);
    list_bodies.reserve(count_bodies);
}

//Free System
void RigidBody_System::free_system(){
   EntitytoDense.clear();
   list_bodies.clear();
}

//Register a Body
void RigidBody_System::register_body(uint16_t id,float mss,float grav_scale,float damp,float angular_damping,bool activ,uint8_t bd_type,bool sleep,bool lock_rot){
   RigidBody_Data body;
   body.mass=mss;
   body.gravity_scale=grav_scale;
   body.last_Angular_Force=0;
   body.Last_ForceX=0;
   body.Last_ForceY=0;
   body.offsetCenterX=0;
   body.offsetCenterY=0;
   body.active=activ;
   body.can_sleep=sleep;
   body.lock_rotations=lock_rot;
   body.bd_type=bd_type;
   body.damping=damp;
   body.angular_damping=angular_damping;
   uint16_t next_id=list_bodies.size();
   EntitytoDense[id]=next_id;
   list_bodies.push_back(body);
}

//Add Force to the Indicated Body by Id
void RigidBody_System::add_force(uint16_t id,float x_force,float y_force){
   RigidBody_Data* rb=get_body(id);
   if(rb==NULL){
      return;
   }
   if(rb->b2bodyPtr==nullptr){
      return;
   }
   if(rb->lock_rotations){
     b2Vec2 force(x_force,y_force);
      rb->b2bodyPtr->ApplyLinearImpulseToCenter(force,true);
   }
   else{
      b2Vec2 offset(rb->offsetCenterX,rb->offsetCenterY);
      b2Vec2 center=rb->b2bodyPtr->GetWorldCenter()+offset;
      b2Vec2 impulse_force(x_force,y_force);
      rb->b2bodyPtr->ApplyLinearImpulse(impulse_force,center,true);
   }
}

//Set the Velocity of Indicated Body by Id
void RigidBody_System::set_velocity(uint16_t id,float x_vel,float y_vel){
   RigidBody_Data* rb=get_body(id);
   if(rb==NULL){
      return;
   }
   if(rb->b2bodyPtr==nullptr){
      return;
   }
   b2Vec2 new_vel(x_vel,y_vel);
   rb->b2bodyPtr->SetLinearVelocity(new_vel);
}

//Set the Angular Velocity of Indicated Body by Id
void RigidBody_System::set_AngularVelocity(uint16_t id,float angular_vel){
   RigidBody_Data* rb=get_body(id);
   if(rb==NULL){
      return;
   }
   if(rb->b2bodyPtr==nullptr){
      return;
   }
   rb->b2bodyPtr->SetAngularVelocity(angular_vel);
}

//Add Angular Force to the Indicated Body by Id
void RigidBody_System::add_AngularForce(uint16_t id,float angular_Force){
   RigidBody_Data* rb=get_body(id);
   if(rb==NULL){
      return;
   }
   if(rb->b2bodyPtr==nullptr){
      return;
   }
   rb->b2bodyPtr->ApplyAngularImpulse(angular_Force,true);
}

//Set transform of Indicated Body by Id
void RigidBody_System::set_transform(uint16_t id,float new_x,float new_y,float new_angle,bool change_angle){

   RigidBody_Data* rb=get_body(id);
   if(rb==NULL){
      return;
   }
   if(rb->b2bodyPtr==nullptr){
      return;
   }
   float angle=rb->b2bodyPtr->GetAngle();
   if(change_angle){
      angle=Math_G::Wrap_Angle(Math_G::to_rad(new_angle));
   }
   b2Vec2 old_pos=rb->b2bodyPtr->GetPosition();
   new_x=Converter::pixelToMetter(new_x);
   new_y=Converter::pixelToMetter(new_y);
   b2Vec2 offset_center(rb->offsetCenterX,rb->offsetCenterY);
   b2Vec2 new_pos(new_x+offset_center.x,new_y-offset_center.y);
   rb->b2bodyPtr->SetTransform(new_pos,angle);
   rb->b2bodyPtr->SetAwake(true);
   old_pos=rb->b2bodyPtr->GetPosition();
}

//Set Active flag of Indicated Body by Id
void RigidBody_System::set_activeBody(uint16_t id,bool new_state){
    RigidBody_Data* rb=get_body(id);
   if(rb==NULL){
      return;
   }
   if(rb->b2bodyPtr==nullptr){
      return;
   }
   rb->b2bodyPtr->SetEnabled(new_state);
}

//get the RigidBody
RigidBody_Data* RigidBody_System::get_body(uint16_t id){
   if(id>=EntitytoDense.size()){
      return NULL;
   }
   if(EntitytoDense[id]>=list_bodies.size()){
      return NULL;
   }
   return &list_bodies[EntitytoDense[id]];
}

//change gravity of body
void RigidBody_System::set_gravityBody_scale(uint16_t id,float val){
    RigidBody_Data* bd=get_body(id);
    if(bd==NULL){
          return;
    }
    bd->gravity_scale=val;
}

//Change Body Type
void RigidBody_System::set_bodyType(uint16_t id,uint8_t type){
   RigidBody_Data* rb=get_body(id);
   if(rb==NULL){
      return;
   }
   rb->bd_type=type;
}

//Exposed Functions to Lua
int RigidBody_System::lua_addForce(lua_State*L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   float force_x=(float) lua_tonumber(L,2);
   float force_y=(float) lua_tonumber(L,3);
   EngineContext::get().get_scene().get_rigidbody_sys()->add_force(id,force_x,force_y);
   return 0;
}

int RigidBody_System::lua_setVelocity(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   float vel_x=(float) lua_tonumber(L,2);
   float vel_y=(float) lua_tonumber(L,3);
   EngineContext::get().get_scene().get_rigidbody_sys()->set_velocity(id,vel_x,vel_y);
   return 0;
}

int RigidBody_System::lua_setTransform(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   float pos_x=(float) lua_tonumber(L,2);
   float pos_y=(float) lua_tonumber(L,3);
   float angle=(float) lua_tonumber(L,4);
   bool change_angle=(bool) lua_toboolean(L,5);
   EngineContext::get().get_scene().get_rigidbody_sys()->set_transform(id,pos_x,pos_y,angle,change_angle);
   return 0;
}

int RigidBody_System::lua_setAngular_Velocity(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   float angular_vel=(float) lua_tonumber(L,2);
   EngineContext::get().get_scene().get_rigidbody_sys()->set_AngularVelocity(id,angular_vel);
   return 0;
}

int RigidBody_System::lua_addAngular_Force(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   float angular_force=(float) lua_tonumber(L,2);
   EngineContext::get().get_scene().get_rigidbody_sys()->add_AngularForce(id,angular_force);
   return 0;
}

int RigidBody_System::lua_setBody_Active(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   bool next_state=(float) lua_toboolean(L,2);
   EngineContext::get().get_scene().get_rigidbody_sys()->set_activeBody(id,next_state);
   return 0;

}

int RigidBody_System::lua_setGravity_Scale(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   float grav_val=(float) lua_tonumber(L,2);
   EngineContext::get().get_scene().get_rigidbody_sys()->set_gravityBody_scale(id,grav_val);
   return 0;
}

int RigidBody_System::lua_setBody_Type(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   uint8_t bd_type=static_cast<uint8_t>(lua_tointeger(L,2));
   EngineContext::get().get_scene().get_rigidbody_sys()->set_bodyType(id,bd_type);
   return 0;
}

int RigidBody_System::lua_get_lastForce(lua_State* L){
  uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
  RigidBody_Data* bd=EngineContext::get().get_scene().get_rigidbody_sys()->get_body(id);
  if(bd==NULL){
      lua_pushnumber(L,static_cast<lua_Number>(0));
      lua_pushnumber(L,static_cast<lua_Number>(0));
      return 2;
  }
  lua_pushnumber(L,static_cast<lua_Number>(bd->Last_ForceX));
  lua_pushnumber(L,static_cast<lua_Number>(bd->Last_ForceY));
  return 2;
}
