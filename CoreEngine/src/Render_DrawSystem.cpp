#include "Render_DrawSystem.h"
#include "math_structs.h"
#include<sstream>
#include<EngineContext.h>

//Init the System
bool Render_DrawSystem::Init_System(){
    splash_win=NULL;
    splash_render=NULL;
    main_render=NULL;
    main_win=NULL;
    if(!(IMG_Init(IMG_INIT_PNG))){
        std::cout<<"PNG init fail"<<std::endl;
         return false;
    }
    if(!(IMG_Init(IMG_INIT_JPG))){
        std::cout<<"JPG init fail"<<std::endl;
        return false;
    }
    int flags=SDL_RENDERER_ACCELERATED;
    splash_win =SDL_CreateWindow( "iniciando", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 400, 400, SDL_WINDOW_SHOWN);
    if(splash_win==NULL){
        std::cout<<"Error Init Splash Windows"<<std::endl;
        return false;
    }
    splash_render=SDL_CreateRenderer(splash_win,-1,0);
    if(splash_render==NULL){
         std::cout<<"Erro Init Splash Renderer"<<std::endl;
         return false;
    }
    SDL_SetRenderDrawColor(splash_render,0,0,0,255);
    SDL_RenderClear(splash_render);
    SDL_RenderPresent(splash_render);
    redraw=REDRAW_ALL;
    return true;
}

//Init the Main Windows
bool Render_DrawSystem::Init_Main_Windows(){
   if(splash_render!=NULL){
       SDL_DestroyRenderer(splash_render);
   }
   if(splash_win!=NULL){
      SDL_DestroyWindow(splash_win);
   }
   std::unordered_map<std::string,std::string> config_win=EngineContext::get().get_config().get_Config_Data("Windows_Config");
   std::vector<std::string> targets={"Width","Height","Title","FullScreen","Target_SizeWidth","Target_SizeHeight"};
   for(std::string id:targets){
      auto it=config_win.find(id);
      if(it==config_win.end()){
          std::cout<<"Fail Load Windows Configuration"<<std::endl;
          return false;
      }
   }
   std::string title=config_win["Title"];
   uint16_t w_win=Converter::strTo_UInt(config_win["Width"]);
   uint16_t h_win=Converter::strTo_UInt(config_win["Height"]);
   uint16_t target_w=Converter::strTo_UInt(config_win["Target_SizeWidth"]);
   uint16_t target_h=Converter::strTo_UInt(config_win["Target_SizeHeight"]);
   uint32_t flags_win=SDL_WINDOW_SHOWN;
   main_win=SDL_CreateWindow( title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w_win, h_win,flags_win);
   if(main_win==NULL){
      std::cout<<"Error Init Main Windows"<<std::endl;
      return false;
   }
   uint32_t flags_render=SDL_RENDERER_ACCELERATED ;
   main_render=SDL_CreateRenderer(main_win,-1,flags_render);
   if(main_render==NULL){
     std::cout<<"Error Init Render of Main Windows"<<std::endl;
      return false;
   }
   SDL_RenderSetLogicalSize(main_render,target_w,target_h);
   SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"0");
   bg_texture=SDL_CreateTexture(main_render,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,target_w,target_h);
   SDL_SetRenderDrawBlendMode(main_render, SDL_BLENDMODE_BLEND);
   return true;
}

//Free System
void Render_DrawSystem::Free_System(){
  if(main_render!=NULL){
      SDL_DestroyRenderer(main_render);
  }
  if(main_win!=NULL){
    SDL_DestroyWindow(main_win);
  }
  if(splash_render!=NULL){
      SDL_DestroyRenderer(splash_render);
  }
  if(splash_win!=NULL){
    SDL_DestroyWindow(splash_win);
  }
  if(bg_texture!=NULL){
    SDL_DestroyTexture(bg_texture);
  }
  redraw=REDRAW_NONE;
  render_queue.clear();
  user_UI_requests.clear();

}

//Reset the Data of System
void Render_DrawSystem::reset_system(){
   redraw=REDRAW_NONE;
   user_UI_requests.clear();
   render_queue.clear();
}

//Request Redraw the Scene
void Render_DrawSystem::request_redraw(uint8_t redraw_type){
   if(redraw==REDRAW_ALL || (redraw!=REDRAW_NONE && redraw_type==REDRAW_NONE)==true ){
      return;
   }
   redraw=redraw_type;
}

//Update the Draw Request from User ,remove the First obsolete request Found
void Render_DrawSystem::update_requests(float dt){
   if(dt>1.0){
      return;
   }
   bool has_remove=false;
   for(uint8_t i=0;i<user_UI_requests.size();i++){
       float time_passed=user_UI_requests[i].count_time;
       time_passed+=dt;
       if(time_passed>=user_UI_requests[i].time_draw && has_remove==false){
          if(user_UI_requests[i].dinamic_text_ptr!=NULL){
            user_UI_requests[i].dinamic_text_ptr->available=true;
          }
          user_UI_requests[i]=user_UI_requests.back();
          user_UI_requests.pop_back();
          has_remove=true;
       }
       else{
           RenderRequest req=user_UI_requests[i];
           req.count_time=time_passed;
           RenderCommand cmd=req.cmd;
           req.last_x+=(req.desplz_x*dt);
           req.last_y+=(req.desplz_y*dt);
           cmd.rect_world.x=req.last_x;
           cmd.rect_world.y=req.last_y;
           req.cmd=cmd;
           user_UI_requests[i]=req;

       }
   }

}

//Draw the Scene
void  Render_DrawSystem::draw_scene(){
    if(redraw==REDRAW_NONE){
        return;
    }
    System_TileMap* tilemap=EngineContext::get().get_scene().get_system_tilemap();
    Camera2D* main_cam=EngineContext::get().get_scene().get_camera();
    SDL_RenderSetClipRect(main_render,NULL);
    draw_tilemap(tilemap,main_cam);
    draw_entities(EngineContext::get().get_scene().get_count_entities(),main_cam);
    draw_Particles(main_cam);
    draw_UI();
    SDL_RenderPresent(main_render);
    redraw=REDRAW_NONE;
    render_queue.clear();

}

//Draw Active Entities
void  Render_DrawSystem::draw_entities(uint16_t num_enities,Camera2D* cam,bool draw_colliders_borders){
    float left_cam=cam->getLeft();
    float right_cam=cam->getRight();
    float top_cam=cam->getTop();
    float bottom_cam=cam->getBottom();
    Transform_System* transf_sys=EngineContext::get().get_scene().get_transform_sys();
    Render_System* render_sys=EngineContext::get().get_scene().get_render_sys();
    RigidBody_System* body_sys=EngineContext::get().get_scene().get_rigidbody_sys();
    float alpha=0.4;
    std:vector<uint16_t> cam_near=cam->get_NearEntities();
    for(uint16_t index:cam_near){
          Entity_Header* header=EngineContext::get().get_scene().get_entity_header(index);
          if(header==NULL){
              continue;
          }
          if(header->active_state==false){
              continue;
          }
          Transform_Data* data_transform=transf_sys->get_transform(index);
          float x=data_transform->x;
          float y=data_transform->y*-1;
          float dif_x=0;
          float dif_y=0;
          float angle=data_transform->angle;
          bool flipped=data_transform->flipped;
          uint16_t scale=data_transform->scale;
          uint16_t width=32;
          uint16_t height=32;
          float screen_x=x-left_cam;
          float screen_y=y-bottom_cam;
          SDL_Rect rect_obj;
          uint16_t color=0;

          std::bitset<64> mask_entity=EngineContext::get().get_scene().get_mask(index);
          bool is_collider=false;
          bool is_rendered=false;
          bool is_composer=false;
          if(HasComponentBit(mask_entity,UI_COMP)){
              continue;
          }
          if(HasComponentBit(mask_entity,COLLIDER_COMP)){
             is_collider=true;
          }

          if(HasComponentBit(mask_entity,RENDER_COMP)){
             is_rendered=true;
          }
          if(HasComponentBit(mask_entity,SPRITECOMPOSER_COMP)){
             is_composer=true;
          }
          if(is_rendered==false &&(is_collider==true && draw_colliders_borders==true)==false){
             continue;
          }
          if(is_collider==true && draw_colliders_borders==true){
             SDL_Rect collider_rect;
             collider_rect.x=screen_x;
             collider_rect.y=screen_y;
             Collider_System* collider_sys=EngineContext::get().get_scene().get_collider_sys();
             Collider_Data* collider=collider_sys->get_collider(index);
             SDL_SetRenderDrawColor(main_render,255,0,0,255);
             if(collider->collider_type==FIGURE_TYPE::FIGURE_CIRCLE){
                collider_rect.w=collider->shape.circle.radius*2;
                collider_rect.h=collider->shape.circle.radius*2;

                SDL_Point pt;
                render_queue.push_back({
                     NULL,
                     collider_rect,
                     rect_obj,
                     color,
                     pt,
                     0,
                     100,
                     false,
                     false,
                     RENDER_BORDER_ONLY
                 });


             }
             else if(collider->collider_type==FIGURE_TYPE::FIGURE_SQUARE){
                collider_rect.w=collider->shape.box.width;
                collider_rect.h=collider->shape.box.height;
                SDL_Point pt;
                render_queue.push_back({
                     NULL,
                     collider_rect,
                     rect_obj,
                     color,
                     pt,
                     0,
                     100,
                     false,
                     false,
                     RENDER_BORDER_ONLY
                 });


             }
          }
          if(is_rendered==false){
            continue;
          }
          textureManager_system texture_sys=EngineContext::get().get_texture_sys();
          Render_data* render_dat=render_sys->get_render(index);
          if(render_dat->visible==false){
             continue;
          }
          SDL_Rect rect_sprite;
          SDL_Texture* tex=texture_sys.get_texture_fromSprite(rect_sprite,render_dat->sprite_id);
          rect_obj.x=screen_x;
          rect_obj.y=screen_y;
          if(tex!=NULL){
            width=rect_sprite.w*scale;
            height=rect_sprite.h*scale;
            rect_obj.x=x-(width*0.5);
            rect_obj.y=y-(height*0.5);
          }
          rect_obj.x-=left_cam;
          rect_obj.y-=bottom_cam;
          rect_obj.w=width;
          rect_obj.h=height;
          bool on_Camera=(x+width>=left_cam)&&(x<=right_cam)&&(y+height>=bottom_cam) &&(y<=top_cam);
          if(on_Camera==false){
              continue;
          }
          if(is_composer){
            float render_x=screen_x;
            float render_y=screen_y;
            if(HasComponentBit(mask_entity,RIGIDBODY_COMP)){
               RigidBody_Data* rb=body_sys->get_body(index);
               float old_x=rb->last_MoveX-left_cam;
               float old_y=(rb->last_MoveY*-1)-bottom_cam;
               render_y=Math_G::lerp_Value(old_y,screen_y,alpha);
               render_x=Math_G::lerp_Value(old_x,screen_x,alpha);
            }
            draw_spriteComposer(index,render_dat->z_index,render_x,render_y,angle,data_transform->initialAngle,flipped);
            continue;
          }
          if(HasComponentBit(mask_entity,RIGIDBODY_COMP)){
               RigidBody_Data* rb=body_sys->get_body(index);
               float old_x=(rb->last_MoveX-(rect_sprite.w*0.5))-left_cam;
               float old_y=((rb->last_MoveY*-1)-(rect_sprite.h*0.5))-bottom_cam;
               rect_obj.y=Math_G::lerp_Value(old_y,rect_obj.y,alpha);
               rect_obj.x=Math_G::lerp_Value(old_x,rect_obj.x,alpha);
          }
          SDL_Point point_pivot;
          point_pivot.x=rect_sprite.w*0.5;
          point_pivot.y=rect_sprite.h*0.5;
          render_queue.push_back({
              tex,
              rect_obj,
              rect_sprite,
              color,
              point_pivot,
              angle,
              render_dat->z_index,
              false,
              flipped,
              RENDER_BORDER_NONE
          });


    }

    std::stable_sort(render_queue.begin(),render_queue.end(),[](const RenderCommand&a, const RenderCommand& b){
        return a.z_index<b.z_index;
    });
    for (const RenderCommand& cmd:render_queue){

        SDL_Texture* tex=cmd.tex_id;
        SDL_Rect rect_world=cmd.rect_world;
        bool render_border=cmd.render_border;
        if(cmd.render_border!=RENDER_BORDER_NONE){
           SDL_SetRenderDrawColor(main_render,255,255,255,255);
           SDL_RenderDrawRect(main_render,&rect_world);
           if(cmd.render_border==RENDER_BORDER_ONLY){
              continue;
           }
        }

        if(tex==NULL){
            SDL_SetRenderDrawColor(main_render,255,255,255,255);
            SDL_RenderFillRect(main_render,&rect_world);
            continue;
        }
        SDL_Rect rect_sprite=cmd.rect_sprite;
        SDL_Point pivot=cmd.pivot;
        uint16_t angle=cmd.angle;
        bool flipped=cmd.flipped;
        auto flip_val=SDL_FLIP_NONE;

        if(flipped){
             flip_val=SDL_FLIP_HORIZONTAL;
        }
        SDL_RenderCopyEx(main_render,tex,&rect_sprite,&rect_world,static_cast<double>(angle),&pivot,flip_val);

    }
    for(RenderLineCommand cmd:lines_requests){

          uint8_t r,g,b,a;
          Converter::unpackRGBA4444(cmd.line_color,r,g,b,a);
          SDL_SetRenderDrawColor(main_render,r,g,b,a);
          uint16_t offset_x=0;
          uint16_t offset_y=0;
          SDL_RenderDrawLine(main_render,cmd.x1,cmd.y1,cmd.x2,cmd.y2);
    }
    lines_requests.clear();
    render_queue.clear();

}

//Draw Particles
void Render_DrawSystem::draw_Particles(Camera2D* cam){
    for (const RenderCommand& cmd:render_queue){

        SDL_Texture* tex=cmd.tex_id;
        SDL_Rect rect_world=cmd.rect_world;
        if(cmd.render_border!=RENDER_BORDER_NONE){
            SDL_SetRenderDrawColor(main_render,255,255,255,255);
            SDL_RenderDrawRect(main_render,&rect_world);
            if(cmd.render_border==RENDER_BORDER_ONLY){
                continue;
            }
        }
        if(tex==NULL){
            uint8_t r,g,b,a;
            Converter::unpackRGBA4444(cmd.color,r,g,b,a);
            SDL_Color color;
            color.r=r;
            color.g=g;
            color.b=b;
            color.a=a;
            SDL_SetRenderDrawColor(main_render,color.r,color.g,color.b,color.a);
            SDL_RenderFillRect(main_render,&rect_world);
            continue;
        }
        SDL_Rect rect_sprite=cmd.rect_sprite;
        SDL_Point pivot=cmd.pivot;
        uint16_t angle=cmd.angle;
        bool flipped=cmd.flipped;
        auto flip_val=SDL_FLIP_NONE;

        if(flipped){
             flip_val=SDL_FLIP_HORIZONTAL;
        }
        SDL_RenderCopyEx(main_render,tex,&rect_sprite,&rect_world,static_cast<double>(angle),&pivot,flip_val);
   }
   render_queue.clear();

}

//Draw UI
void Render_DrawSystem::draw_UI(){

    textureManager_system texture_sys=EngineContext::get().get_texture_sys();
    Fonts_System font_sys=EngineContext::get().get_font_sys();

    Transform_System* transf_sys=EngineContext::get().get_scene().get_transform_sys();
    Render_System* render_sys=EngineContext::get().get_scene().get_render_sys();
    UI_System* ui_sys=EngineContext::get().get_scene().get_UI_sys();
    Camera2D* cam=EngineContext::get().get_scene().get_camera();
    std::vector<uint16_t> view_size=cam->get_viewPort_Size();
    uint16_t w_view=view_size[0];
    uint16_t h_view=view_size[1];
    for (RenderRequest request:user_UI_requests){
         render_queue.push_back(request.cmd);
    }
    uint16_t last_panel_container=0xFFFF;

    for(uint16_t i=0;i<EngineContext::get().get_scene().get_count_entities();i++){
          std::bitset<64> mask_entity=EngineContext::get().get_scene().get_mask(i);
          if(HasComponentBit(mask_entity,UI_COMP)==false){
             continue;
          }
          UI_header* header=ui_sys->get_UIHeader(i);
          if(header->active_state==UI_ACTIVE_STATE_INACTIVE){
               continue;
          }
          uint16_t parent_panel=header->id_panel;
          Panel* parent_panel_data=NULL;
          int16_t parent_scroll_X=0;
          int16_t parent_scroll_Y=0;
          if(parent_panel<EngineContext::get().get_scene().get_count_entities()){
             parent_panel_data=ui_sys->get_panel(parent_panel);
             if(parent_panel_data!=NULL){
                 parent_scroll_X=parent_panel_data->offset_scrollX;
                 parent_scroll_Y=parent_panel_data->offset_scrollY;
             }
          }
          if(parent_panel!=last_panel_container){
              last_panel_container=parent_panel;
              if(parent_panel_data==NULL){
                 SDL_RenderSetClipRect(main_render,NULL);
              }
              else{
                 SDL_Rect rect_container;

                 UI_header* container_header=ui_sys->get_UIHeader(parent_panel);
                 rect_container.x=container_header->centerX-container_header->half_width;
                 rect_container.y=container_header->centerY-container_header->half_height;
                 rect_container.w=container_header->half_width*2;
                 rect_container.h=container_header->half_height*2;
                 SDL_RenderSetClipRect(main_render,&rect_container);
              }
          }
          int16_t screen_x=header->centerX-parent_scroll_X;
          int16_t screen_y=header->centerY-parent_scroll_Y;

          if(screen_x+header->half_width<0 || screen_x-header->half_width>=w_view){

              continue;
          }
          if(screen_y+header->half_height<0 || screen_y-header->half_height>=h_view){
              continue;
          }
          screen_x-=header->half_width;
          screen_y-=header->half_height;
          bool flipped=false;
          uint16_t width=32;
          uint16_t height=32;
          SDL_Rect rect;
          SDL_Rect fg_rect;
          uint16_t color=0;
          uint16_t fg_color=0;
          bool is_rendered=false;
          bool is_composer=false;
          bool draw_bg=false;
          bool draw_fg=false;
          uint16_t bg_color=0;
          uint16_t angle_sprite=0;
          SDL_Rect bg_rect;
          uint8_t z_index=0;
          bool can_draw_scrollbars=false;
          SDL_Rect rect_container_scroll;


          if(HasComponentBit(mask_entity,RENDER_COMP)){
             is_rendered=true;
          }
          if(HasComponentBit(mask_entity,SPRITECOMPOSER_COMP)){
             is_composer=true;
          }
          SDL_Texture* tex=NULL;
          SDL_Texture* fg_tex=NULL;
          SDL_Texture* bg_tex=NULL;
          SDL_Rect rect_sprite;
          SDL_Rect fg_sprite_rect;
          SDL_Rect bg_sprite_rect;
          if(is_rendered){
             Render_data* render_dat=render_sys->get_render(i);
             if(render_dat->visible==false){
                 continue;
             }
             z_index=render_dat->z_index;
             tex=texture_sys.get_texture_fromSprite(rect_sprite,render_dat->sprite_id);
          }

          if(tex!=NULL){
            width=rect_sprite.w;
            height=rect_sprite.h;
          }

          uint8_t border=RENDER_BORDER_NONE;
          uint8_t bg_border=RENDER_BORDER_NONE;
          uint16_t border_color=0;
          rect.w=width;
          rect.h=height;
          rect.x=screen_x;
          rect.y=screen_y;


          Label* lbl=ui_sys->get_label(i);
          ScrollBar* scroll=ui_sys->get_scrollbar(i);
          bool use_color=false;
          bool ignore_ui=false;
          switch(header->main_type){
             case UI_BUTTON:{
                Button* btn=ui_sys->get_button(i);
                if(btn!=NULL){
                   color=btn->colors_states[btn->actual_state];
                   if(tex!=NULL){
                      if(is_composer){
                          SDL_Rect rect_composer;
                          draw_UiSpriteComposer(i,z_index,screen_x,screen_y,rect_composer);
                          ignore_ui=true;
                          break;
                      }
                   }
                   else{
                     use_color=true;
                     rect.x=screen_x;
                     rect.y=screen_y;
                     rect.w=header->half_width*2;
                     rect.h=header->half_height*2;

                  }
                }
                break;
             }
             case UI_PANEL:{
                Panel* pnl=ui_sys->get_panel(i);
                if(pnl!=NULL){
                   can_draw_scrollbars=true;
                   if(tex!=NULL && is_composer){
                        SDL_Rect rect_composer;
                        draw_UiSpriteComposer(i,z_index,screen_x,screen_y,rect_composer);
                        rect_container_scroll=rect_composer;
                        ignore_ui=true;
                        break;
                    }
                    else{
                      tex=NULL;
                      use_color=true;
                      color=pnl->bg_color;
                      rect.x=screen_x;
                      rect.y=screen_y;
                      rect.w=header->half_width*2;
                      rect.h=header->half_height*2;
                      rect_container_scroll=rect;
                      if(pnl->draw_border){
                         border=RENDER_BORDER_ONLY;
                         border_color=pnl->border_color;
                      }
                    }

                }
                break;
             }
             case UI_VALUEBAR:{
               ValueBar* bar=ui_sys->get_valueBar(i);
               if(bar!=NULL){
                  bg_rect.x=rect.x;
                  bg_rect.y=rect.y;
                  bg_rect.w=bar->layout.width;
                  bg_rect.h=bar->layout.height;
                  rect.w=bg_rect.w;
                  rect.h=bg_rect.h;
                  use_color=bar->visuals.color_style.use_color;
                  draw_bg=true;
                  if(bar->layout.orientation==UI_ORIENTATION_HORIZONTAL){
                     rect.w=bar->state.value_bar*bar->layout.width;
                  }
                  else{
                     rect.h=bar->state.value_bar*bar->layout.height;
                  }
                  tex=NULL;
                  if(use_color){
                    bg_color=bar->visuals.color_style.bg_color;
                    uint8_t index_color=bar->visuals.actual_state;
                    color=bar->visuals.color_style.colors_state[index_color];
                    uint8_t border_val=bar->visuals.color_style.border;
                    if(border_val>0){
                        bg_border=RENDER_BORDER_APPEND;
                        bg_rect.x-=border_val;
                        bg_rect.y-=border_val;
                        bg_rect.w+=border_val*2;
                        bg_rect.h+=border_val*2;

                     }
                  }
                  else{
                     draw_bg=false;
                     draw_Valuebar_Sprites(bg_rect,rect,z_index,bar,ui_sys);
                  }
               }
               break;
             }
             case UI_SLIDER:{
               Slider* slider=ui_sys->get_slider(i);
               if(slider!=NULL){
                  bg_rect.x=rect.x;
                  bg_rect.y=rect.y;
                  bg_rect.w=slider->layout.max_w;
                  bg_rect.h=slider->layout.max_h;
                  rect.w=bg_rect.w;
                  rect.h=bg_rect.h;
                  bg_color=slider->visual.bg_color[0];
                  color=slider->visual.bar_color[0];
                  fg_color=slider->visual.slider_color[slider->visual.actual_state];
                  if(header->active_state==UI_ACTIVE_STATE_DISABLED){
                     bg_color=slider->visual.bg_color[1];
                     color=slider->visual.bar_color[1];
                  }
                  use_color=true;
                  draw_bg=true;
                  draw_fg=true;
                  fg_tex=texture_sys.get_texture_fromSprite(fg_sprite_rect,slider->visual.slider_sprite[slider->visual.actual_state]);
                  float min_size=std::min(bg_rect.w,bg_rect.h);
                  fg_rect.w=min_size;
                  fg_rect.h=min_size;
                  fg_rect.x=rect.x;
                  fg_rect.y=rect.y;
                  if(slider->layout.orientation==UI_ORIENTATION_HORIZONTAL){
                     rect.w=slider->state.value*slider->layout.max_w;
                     fg_rect.x=(rect.x+rect.w)-fg_rect.w;
                     float porcent_increment=0.2;
                     uint16_t offset_y=fg_rect.h*porcent_increment;
                     fg_rect.h+=offset_y*2;
                     fg_rect.y-=offset_y;
                  }
                  else{
                     rect.h=slider->state.value*slider->layout.max_h;
                     rect.y=(rect.y+slider->layout.max_h)-rect.h;
                     fg_rect.y=(rect.y)-fg_rect.h;
                     float porcent_increment=0.2;
                     uint16_t offset_x=fg_rect.w*porcent_increment;
                     fg_rect.w+=offset_x*2;
                     fg_rect.x-=offset_x;
                  }

               }
                break;
             }
             case UI_CHECKBUTTON:{
                CheckButton* check=ui_sys->get_checkBtn(i);
                if(check!=NULL){
                     if(tex==NULL){
                        use_color=true;
                        draw_bg=true;
                        rect.w=header->half_width*2;
                        rect.h=header->half_height*2;
                        bg_color=(check->state!=OPTION_CHECKED)?check->colors_states[check->state]:check->colors_states[OPTION_UNCHECKED];
                        color=0;
                        bg_rect.x=rect.x;
                        bg_rect.y=rect.y;
                        bg_rect.w=rect.w;
                        bg_rect.h=rect.h;
                        if(check->state==OPTION_CHECKED){
                              color=check->colors_states[OPTION_CHECKED];
                              float reduce_factor=0.125;
                              uint16_t w_reduce=rect.w*reduce_factor;
                              uint16_t h_reduce=rect.h*reduce_factor;
                              rect.w-=w_reduce*2;
                              rect.h-=h_reduce*2;
                              rect.x+=w_reduce;
                              rect.y+=h_reduce;
                        }

                     }
                }
                break;
             }
             case UI_RADIOBUTTON:{
                Radio_Button* btn=ui_sys->get_radioBtn(i);
                if(btn!=NULL){
                     if(tex==NULL){
                        use_color=true;
                        draw_bg=true;
                        rect.w=header->half_width*2;
                        rect.h=header->half_height*2;
                        bg_rect.x=rect.x;
                        bg_rect.y=rect.y;
                        bg_rect.w=rect.w;
                        bg_rect.h=rect.h;
                        color=0;
                        bg_color=(btn->data.state!=OPTION_CHECKED)?btn->visual.colors[btn->data.state]:btn->visual.colors[OPTION_UNCHECKED];
                        if(btn->data.state==OPTION_CHECKED){
                              color=btn->visual.colors[OPTION_CHECKED];

                              float reduce_factor=0.125;
                              uint16_t w_reduce=rect.w*reduce_factor;
                              uint16_t h_reduce=rect.h*reduce_factor;
                              rect.w-=w_reduce*2;
                              rect.h-=h_reduce*2;
                              rect.x+=w_reduce;
                              rect.y+=h_reduce;

                        }

                     }
                }
                break;
             }
             case UI_ICON:{
                if(tex!=NULL && is_composer){
                    SDL_Rect ref_rect;
                    draw_UiSpriteComposer(i,z_index,screen_x,screen_y,ref_rect);
                    ignore_ui=true;
                }
                if(tex==NULL){
                    use_color=true;
                    color=0xFFFF;
                }
             }
             case UI_TEXTFIELD:{
                 break;
             }
             case UI_COMBOBOX:{
                ComboBox* box=ui_sys->get_comboBox(i);
                if(box!=NULL){
                    draw_bg=true;
                    use_color=true;
                    draw_fg=true;
                    bg_rect.x=rect.x;
                    bg_rect.y=rect.y;
                    bg_rect.w=box->layout.width_box;
                    uint16_t sz_btn=box->layout.min_height*box->layout.porceSize_btn;

                    bool disabled_widget=(header->active_state==UI_ACTIVE_STATE_DISABLED)?true:false;
                    if(box->layout.open==false){
                        bg_rect.h=box->layout.min_height;
                        color=0;
                    }
                    else{
                        can_draw_scrollbars=true;
                        bg_rect.h=box->layout.min_height+box->layout.max_height;
                        if(box->data.selected_item==-1){
                             color=0;
                        }
                        else{
                           rect.h=box->layout.min_height;
                           rect.w=box->layout.width_box;
                           rect.y=bg_rect.y+(((box->data.selected_item+1)-box->layout.offset_items)*box->layout.min_height);
                           color=box->visual.color_style.itemgBg_color;
                           if((box->data.selected_item-box->layout.offset_items)<0){
                              color=0;
                           }
                        }
                        rect_container_scroll=bg_rect;
                        rect_container_scroll.y+=box->layout.min_height;
                        rect_container_scroll.h-=box->layout.max_height;
                        SDL_Rect text_rect={bg_rect.x,bg_rect.y+box->layout.min_height,box->layout.width_box,box->layout.min_height};
                        text_rect.y-=(box->layout.offset_items*text_rect.h);
                        Bitmap_Font* font_target=font_sys.get_font(box->visual.font_id);
                        uint16_t start_index=box->layout.offset_items;
                        uint16_t end_index=start_index+box->layout.max_showItems;
                        draw_textList(start_index,end_index,font_target,text_rect,box->data.items,box->data.items_states,box->visual.color_style.items_colors,box->visual.saved_texts,z_index+1,0,0,UI_ORIENTATION_VERTICAL,disabled_widget);

                    }

                    rect.w=box->layout.width_box;
                    rect.h=box->layout.min_height;
                    fg_rect.w=sz_btn;
                    fg_rect.h=sz_btn;
                    fg_rect.x=(bg_rect.x+bg_rect.w)-sz_btn;
                    fg_rect.y=bg_rect.y;
                    fg_color=box->visual.color_style.button_colors[0];
                    bg_color=box->visual.color_style.bg_colors[0];
                    if(header->active_state==UI_ACTIVE_STATE_DISABLED){
                         bg_color=box->visual.color_style.bg_colors[1];
                         fg_color=box->visual.color_style.button_colors[1];
                         fg_tex=texture_sys.get_texture_fromSprite(fg_sprite_rect,box->visual.sprite_btn[1]);
                         color=0;
                    }
                    else{
                        fg_tex=texture_sys.get_texture_fromSprite(fg_sprite_rect,box->visual.sprite_btn[0]);
                    }

                }
                break;
             }
             case UI_LIST:{
                List_Box* list_bx=ui_sys->get_list_box(i);
                if(list_bx!=NULL){
                     SDL_Rect rect_text;
                     rect.h=header->half_height*2;
                     rect.w=header->half_width*2;
                     can_draw_scrollbars=true;
                     if(is_composer){
                        draw_UiSpriteComposer(i,z_index,header->centerX,header->centerY,rect_container_scroll);
                     }
                     else{
                         bg_rect.x=rect.x;
                         bg_rect.y=rect.y;
                         bg_rect.h=rect.h;
                         bg_rect.w=rect.w;
                         rect_container_scroll.x=bg_rect.x;
                         rect_container_scroll.y=bg_rect.y;
                         rect_container_scroll.w=bg_rect.h;
                         rect_container_scroll.w=bg_rect.w;
                         draw_bg=true;
                         bg_color=list_bx->visual.bg_color[0];
                     }
                     rect.h=list_bx->layout.heigth_items;
                     rect.w=list_bx->layout.width_items;

                     int16_t target_item=list_bx->data.selected_item;
                     rect_text.w=list_bx->layout.width_items;
                     rect_text.h=list_bx->layout.heigth_items;
                     rect_text.x=bg_rect.x;
                     rect_text.y=bg_rect.y;
                     uint16_t first_index,last_index;
                     first_index=list_bx->layout.offset;
                     last_index=first_index+list_bx->layout.max_item_show;
                     Bitmap_Font* font_target=font_sys.get_font(list_bx->visual.font_id);
                     if(list_bx->layout.direction_items==UI_ORIENTATION_VERTICAL){
                        rect_text.y-=((list_bx->layout.offset*rect_text.h)+(list_bx->layout.offset*list_bx->layout.Separation_ItemsY));
                     }
                     else{
                        rect_text.x-=((list_bx->layout.offset*rect_text.w)+(list_bx->layout.offset*list_bx->layout.Separation_ItemsX));
                     }
                     bool disabled_text=(header->active_state==UI_ACTIVE_STATE_DISABLED)?true:false;
                     draw_textList(first_index,last_index,font_target,rect_text,list_bx->data.items,list_bx->data.items_states,list_bx->visual.items_colors,list_bx->visual.saved_Itemstext_textures,z_index+1,list_bx->layout.Separation_ItemsX,list_bx->layout.Separation_ItemsY,list_bx->layout.direction_items,disabled_text);

                     if(target_item!=-1){

                        target_item-=list_bx->layout.offset;
                        if(list_bx->layout.direction_items==UI_ORIENTATION_VERTICAL){
                           rect.y=bg_rect.y+((target_item*rect.h)+(target_item*list_bx->layout.Separation_ItemsY));

                        }
                        else{
                           rect.x=bg_rect.x+((target_item*rect.w)+(target_item*list_bx->layout.Separation_ItemsX));

                        }
                        color=list_bx->visual.item_bg_color;
                        use_color=true;
                        if(target_item>=list_bx->layout.max_item_show){
                              color=0;
                        }
                        fg_tex=texture_sys.get_texture_fromSprite(fg_sprite_rect,list_bx->visual.icon_sprite);
                        if(fg_tex!=NULL){
                            draw_fg=true;
                            fg_rect.x=rect.x-fg_sprite_rect.w;
                            fg_rect.y=rect.y;
                            fg_rect.w=fg_sprite_rect.w;
                            fg_rect.h=fg_sprite_rect.h;
                        }
                     }
                     else{
                         color=0;
                     }
                     if(header->active_state==UI_ACTIVE_STATE_DISABLED){
                          bg_color=list_bx->visual.bg_color[1];
                          color=0;
                          draw_fg=false;
                     }
                }
                break;
             }
             default:break;

          }


          SDL_Point point_pivot;
          point_pivot.x=rect_sprite.w*0.5;
          point_pivot.y=rect_sprite.h*0.5;

          if(ignore_ui==false){
                if(draw_bg){
                   SDL_Point bg_point;
                   bg_point.x=bg_sprite_rect.w*0.5;
                   bg_point.y=bg_sprite_rect.h*0.5;
                   bool use_bg_color=true;
                   if(bg_tex!=NULL){
                      use_bg_color=false;
                   }
                   RenderCommand cmd_bg;
                   cmd_bg.rect_world=bg_rect;
                   cmd_bg.z_index=z_index-1;
                   cmd_bg.use_color=use_bg_color;
                   cmd_bg.color=bg_color;
                   cmd_bg.flipped=false;
                   cmd_bg.pivot=bg_point;
                   cmd_bg.angle=0;
                   cmd_bg.rect_sprite=bg_sprite_rect;
                   cmd_bg.render_border=bg_border;
                   cmd_bg.tex_id=bg_tex;
                   render_queue.push_back(cmd_bg);
                }
                if(draw_fg){
                   bool use_fg_color=true;
                   if(fg_tex!=NULL){
                      use_fg_color=false;
                   }
                   SDL_Point fg_point;
                   fg_point.x=fg_sprite_rect.w*0.5;
                   fg_point.y=fg_sprite_rect.h*0.5;

                   RenderCommand cmd_fg;
                   cmd_fg.rect_world=fg_rect;
                   cmd_fg.z_index=z_index+1;
                   cmd_fg.use_color=use_fg_color;
                   cmd_fg.color=fg_color;
                   cmd_fg.flipped=false;
                   cmd_fg.pivot=fg_point;
                   cmd_fg.angle=0;
                   cmd_fg.rect_sprite=fg_sprite_rect;
                   cmd_fg.render_border=RENDER_BORDER_NONE;
                   cmd_fg.tex_id=fg_tex;
                   render_queue.push_back(cmd_fg);
                }
                RenderCommand cmd_ui;
                cmd_ui.tex_id=tex;
                cmd_ui.rect_world=rect;
                cmd_ui.rect_sprite=rect_sprite;
                cmd_ui.color=color;
                cmd_ui.angle=angle_sprite;
                cmd_ui.z_index=z_index;
                cmd_ui.pivot=point_pivot;
                cmd_ui.use_color=use_color;
                cmd_ui.render_border=RENDER_BORDER_NONE;
                cmd_ui.flipped=flipped;
                render_queue.push_back(cmd_ui);

                if(border!=RENDER_BORDER_NONE){
                    RenderCommand cmd;
                    cmd.tex_id=NULL;
                    cmd.rect_world=rect;
                    cmd.color=border_color;
                    cmd.render_border=border;
                    cmd.z_index=z_index+1;
                    render_queue.push_back(cmd);
               }
          }
          //Draw Scrollbar of Components
          if(can_draw_scrollbars==true &&scroll!=NULL ){
              draw_scrollBar(scroll,rect_container_scroll,z_index);

          }
          //draw Text Only if has Texture
          if(lbl!=NULL ){

             RenderCommand lbl_command;
             SDL_Rect rect_font;
             SDL_Rect rect_lbl;
             rect_lbl.x=screen_x+lbl->layout.offsetx;
             rect_lbl.y=screen_y+lbl->layout.offsety;
             rect_lbl.w=0;
             rect_lbl.h=0;
             Bitmap_Font* font=font_sys.get_font(lbl->visual.font_index);
             if(font==NULL){
                 continue;
             }
             SDL_Texture* text_texture= draw_text(lbl,rect_font,font);
             if(text_texture==NULL){
                 continue;
             }
             rect_lbl.w=rect_font.w;
             rect_lbl.h=rect_font.h;
             uint16_t color_lbl=lbl->visual.text_color;
             lbl_command.z_index=z_index+1;
             lbl_command.angle=0;
             lbl_command.flipped=false;
             lbl_command.pivot=point_pivot;
             lbl_command.render_border=RENDER_BORDER_NONE;
             lbl_command.use_color=true;
             lbl_command.color=color_lbl;
             lbl_command.rect_world=rect_lbl;
             lbl_command.rect_sprite=rect_font;
             lbl_command.tex_id=text_texture;
             render_queue.push_back(lbl_command);
          }
    }

    std::stable_sort(render_queue.begin(),render_queue.end(),[](const RenderCommand&a, const RenderCommand& b){
        return a.z_index<b.z_index;
    });
    for (const RenderCommand& cmd:render_queue){

        SDL_Texture* tex=cmd.tex_id;
        SDL_Rect rect_world=cmd.rect_world;
        if(cmd.render_border!=RENDER_BORDER_NONE){
            uint8_t r,g,b,a;
            Converter::unpackRGBA4444(cmd.color,r,g,b,a);
            SDL_SetRenderDrawColor(main_render,r,g,b,a);
            SDL_RenderDrawRect(main_render,&rect_world);
            if(cmd.render_border==RENDER_BORDER_ONLY){
                 continue;
            }

        }
        if(tex==NULL && cmd.use_color){
            uint8_t r,g,b,a;
            Converter::unpackRGBA4444(cmd.color,r,g,b,a);
            SDL_SetRenderDrawColor(main_render,r,g,b,a);
            SDL_RenderFillRect(main_render,&rect_world);
            continue;
        }
        if(tex==NULL){
             continue;
        }
        SDL_Rect rect_sprite=cmd.rect_sprite;
        SDL_Point pivot=cmd.pivot;
        uint16_t angle=cmd.angle;
        bool flipped=cmd.flipped;
        auto flip_val=SDL_FLIP_NONE;

        if(flipped){
             flip_val=SDL_FLIP_HORIZONTAL;
        }
        if(cmd.use_color){
            uint8_t r,g,b,a;
            Converter::unpackRGBA4444(cmd.color,r,g,b,a);
            SDL_SetTextureColorMod(tex,r,g,b);
            SDL_RenderCopyEx(main_render,tex,&rect_sprite,&rect_world,static_cast<double>(angle),&pivot,flip_val);
            SDL_SetTextureColorMod(tex,255,255,255);

        }
        else{
            SDL_RenderCopyEx(main_render,tex,&rect_sprite,&rect_world,static_cast<double>(angle),&pivot,flip_val);
        }

    }
    render_queue.clear();

}


//Draw a Text
SDL_Texture* Render_DrawSystem::draw_text(Label*lbl,SDL_Rect& rect,Bitmap_Font* target_font){
   if( lbl==NULL || target_font==NULL ){
      return NULL;
   }
   if(lbl->layout.label_boxHeight<=0 || lbl->layout.label_boxWidth<=0){
      return NULL;
   }

    Rendered_Text* last_text=EngineContext::get().get_font_sys().get_Rendered_Text(lbl->visual.texture_label);
    rect.x=0;
    rect.y=0;
    rect.w=0;
    rect.h=0;
    if(last_text!=NULL && lbl->state.has_modify==false){
        rect.w=last_text->width;
        rect.h=last_text->height;
        return last_text->texture_text;
    }

    std::string text=lbl->state.text_label;

    uint16_t width_box=lbl->layout.label_boxWidth;
    uint16_t height_box=lbl->layout.label_boxHeight;

    SDL_Texture* font_texture=target_font->get_texture();

    if(font_texture==NULL){
         return NULL;
    }
    SDL_Texture* initial_target=SDL_GetRenderTarget(main_render);
    SDL_Texture* new_text_texture=NULL;
    bool new_texture=false;
    if(lbl->state.has_modify==true && last_text!=NULL){
        new_text_texture=last_text->texture_text;
        lbl->state.has_modify=false;
    }
    if(new_text_texture==NULL){
        new_text_texture=SDL_CreateTexture(main_render,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_TARGET,width_box,height_box);
        SDL_SetTextureBlendMode(new_text_texture,SDL_BLENDMODE_BLEND);
        new_texture=true;
    }

    SDL_SetRenderTarget(main_render,new_text_texture);
    SDL_SetRenderDrawColor(main_render,0,0,0,0);
    SDL_RenderClear(main_render);
    uint16_t last_x=0;
    uint16_t last_y=0;
    std::vector<std::string> lines;
    if(lbl->layout.single_line){
         lines={text};
    }
    else{
       text=wrap_text(text,width_box,target_font);
       std::vector<char> ignore_chars;
       lines=Converter::str_toVect(text,'\n',ignore_chars);
    }
    uint8_t line_h=0;
    for(std::string temp_text:lines){
         if(temp_text.empty()){
             continue;
         }
         if(lbl->layout.align!=LABEL_ALIGN_LEFT){
            uint16_t w_line=target_font->get_expected_width(temp_text);
            int16_t dif=width_box-w_line;
            if(dif>0  ){

                if(lbl->layout.align==LABEL_ALIGN_CENTER){
                    last_x=dif/2;
                }
                else{
                    last_x=dif;
                }
            }
         }
         for(uint8_t i=0;i<temp_text.length();i++){
             char c=temp_text[i];
             Glyph* letter=target_font->get_letter(c,FONT_VARIANT_NORMAL);
             if(letter==NULL){
               continue;
            }
            if(line_h==0){
                line_h=letter->h;
            }
            SDL_Rect rect_letter;
            rect_letter.x=letter->x;
            rect_letter.y=letter->y;
            rect_letter.w=letter->w;
            rect_letter.h=letter->h;
            SDL_Rect rect_pos;
            rect_pos.x=last_x;
            rect_pos.y=last_y;
            rect_pos.w=letter->w;
            rect_pos.h=letter->h;
            SDL_RenderCopy(main_render,font_texture,&rect_letter,&rect_pos);
            last_x+=letter->w;
         }
         last_x=0;
         last_y+=line_h;
    }
    if(new_texture){
       lbl->visual.texture_label=EngineContext::get().get_font_sys().save_text(new_text_texture,width_box,height_box);
    }
    rect.w=width_box;
    rect.h=height_box;
    SDL_SetRenderTarget(main_render,initial_target);
    return new_text_texture;

}
//Draw the Text for ListBox or Combobox
void Render_DrawSystem::draw_textList(uint16_t first_index,uint16_t last_index,Bitmap_Font* font,SDL_Rect rect_text_first_item,std::vector<std::string> items,std::vector<uint8_t> items_states,std::vector<uint16_t>items_colors,std::vector<uint8_t>& items_textures,int8_t z_index,uint16_t separationX,uint16_t separationY,uint8_t orientation,bool disabled_text){

   if(font==NULL){
     return;
   }
   SDL_Texture* texture_font=font->get_texture();
   if(texture_font==NULL){
      return;
   }
   SDL_Texture* initial_target=SDL_GetRenderTarget(main_render);
   for(uint16_t i=first_index;i<last_index;i++){
      if(i>=items.size()){
        break;
      }
      Rendered_Text* itemText_render=EngineContext::get().get_font_sys().get_Rendered_Text(items_textures[i]);
      RenderCommand cmd;
      SDL_Rect rect_text;
      rect_text.w=rect_text_first_item.w;
      rect_text.h=rect_text_first_item.h;
      rect_text.x=rect_text_first_item.x;
      rect_text.y=rect_text_first_item.y;
      if(orientation==UI_ORIENTATION_HORIZONTAL){
          rect_text.x+=(i*rect_text_first_item.w)+(i*separationX);
      }
      else{
        rect_text.y+=(i*rect_text_first_item.h)+(i*separationY);
      }
      if(itemText_render!=NULL){
         SDL_Texture* texture_item=itemText_render->texture_text;
         if(texture_item!=NULL){
              SDL_Point pt;
              SDL_Rect rect_texture={0,0,itemText_render->width,itemText_render->height};
              pt.x=rect_texture.w*0.5;
              pt.y=rect_texture.h*0.5;
              cmd.angle=0;
              cmd.use_color=true;
              cmd.color=(disabled_text==false)?items_colors[items_states[i]]:items_colors[UI_STATE_DISABLED];
              cmd.tex_id=texture_item;
              cmd.rect_world=rect_text;
              cmd.rect_sprite=rect_texture;
              cmd.z_index=z_index;
              cmd.render_border=RENDER_BORDER_NONE;
              cmd.flipped=false;
              cmd.pivot=pt;
              render_queue.push_back(cmd);
              continue;
         }
      }
      SDL_Texture* text_texture=SDL_CreateTexture(main_render,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,rect_text_first_item.w,rect_text_first_item.h);
      SDL_SetTextureBlendMode(text_texture,SDL_BLENDMODE_BLEND);
      SDL_SetRenderTarget(main_render,text_texture);
      std::string text=items[i];
      uint16_t posChar_X=0;

      for(uint8_t i=0;i<text.length();i++){
         char c=text[i];
         Glyph* temp_glyph=font->get_letter(c,FONT_VARIANT_NORMAL);
         if(temp_glyph==NULL){
             continue;
         }
         SDL_Rect glyph_rect={temp_glyph->x,temp_glyph->y,temp_glyph->w,temp_glyph->h};
         SDL_Rect char_rect={posChar_X,0,glyph_rect.w,glyph_rect.h};
         SDL_RenderCopy(main_render,texture_font,&glyph_rect,&char_rect);
         posChar_X+=temp_glyph->w;
      }
      items_textures[i]=EngineContext::get().get_font_sys().save_text(text_texture,rect_text.w,rect_text.h);
      SDL_SetRenderTarget(main_render,initial_target);
      SDL_Point pt;
      SDL_Rect rect_texture={0,0,rect_text.w,rect_text.h};
      pt.x=rect_texture.w*0.5;
      pt.y=rect_texture.h*0.5;
      cmd.angle=0;
      cmd.rect_world=rect_text;
      cmd.rect_sprite= rect_texture;
      cmd.color=(disabled_text==false)?items_colors[items_states[i]]:items_colors[UI_STATE_DISABLED];
      cmd.use_color=true;
      cmd.z_index=z_index;
      cmd.tex_id=text_texture;
      cmd.pivot=pt;
      cmd.flipped=false;
      cmd.render_border=RENDER_BORDER_NONE;
      render_queue.push_back(cmd);
   }
   SDL_SetRenderTarget(main_render,initial_target);
}


//draw the Extremes of ValueBars
void Render_DrawSystem::draw_extrem_ValueBar(SDL_Texture* tex,SDL_Rect world_rect,SDL_Rect sprite_rect,int8_t z_index){
    SDL_Point point;
    point.x=sprite_rect.w*0.5;
    point.y=sprite_rect.h*0.5;
    RenderCommand cmd;
    cmd.angle=0;
    cmd.flipped=false;
    cmd.tex_id=tex;
    cmd.rect_sprite=sprite_rect;
    cmd.rect_world=world_rect;
    cmd.render_border=RENDER_BORDER_NONE;
    cmd.z_index=z_index-1;
    cmd.pivot=point;
    cmd.use_color=false;
    render_queue.push_back(cmd);
}


//Draw a ValueBar Sprites
bool Render_DrawSystem::draw_Valuebar_Sprites(SDL_Rect bg_rect,SDL_Rect bar_rect,int8_t z_index,ValueBar* bar,UI_System* ui_sys){
     if(bar==NULL || ui_sys==NULL){
          return false;
     }

     //get the main texture and requerids Sprite Rects
     SDL_Rect ref_rect;
     textureManager_system texture_sys=EngineContext::get().get_texture_sys();
     SDL_Texture* main_tex= texture_sys.get_texture_fromSprite(ref_rect,bar->visuals.spriteStyle.sprites_bar[VALUEBAR_STATE_COMPLETE]);
     if(main_tex==NULL){
         return false;
     }
     SDL_Rect extremeBg_left_rect=texture_sys.get_RectSprite(bar->visuals.spriteStyle.sprites_bg[0]);
     SDL_Rect centerBg_rect=texture_sys.get_RectSprite(bar->visuals.spriteStyle.sprites_bg[1]);
     SDL_Rect extremeBg_right_rect=texture_sys.get_RectSprite(bar->visuals.spriteStyle.sprites_bg[2]);

     uint16_t actual_pos=0;
     uint16_t end_pos=0;
     uint16_t end_bg=0;
     uint16_t target_size=0;
     bool bar_finished=false;

     //Calculate Start and End Points
     if(bar->layout.orientation==UI_ORIENTATION_HORIZONTAL){
         actual_pos=bar_rect.x;
         end_pos=bar_rect.x+bar_rect.w;
         target_size=ref_rect.w;
         end_bg=bg_rect.x+bg_rect.w;

     }
     else{
        actual_pos=bar_rect.y;
        end_pos=bar_rect.y+bar_rect.h;
        target_size=ref_rect.h;
        end_bg=bg_rect.y+bg_rect.h;
     }

     //draw extremes of Bg
     if(extremeBg_left_rect.w!=0 && extremeBg_left_rect.h!=0){

         SDL_Rect rect_left;
         rect_left.w=extremeBg_left_rect.w;
         rect_left.h=extremeBg_left_rect.h;
         if(bar->layout.orientation==UI_ORIENTATION_HORIZONTAL){
            rect_left.x=bg_rect.x-rect_left.w;
            rect_left.y=bg_rect.y;
         }
         else{
            rect_left.x=bg_rect.x;
            rect_left.y=bg_rect.y-rect_left.h;
         }
         draw_extrem_ValueBar(main_tex,rect_left,extremeBg_left_rect,z_index);

     }
     if(extremeBg_right_rect.w!=0 && extremeBg_right_rect.h!=0){
         SDL_Rect rect_right;
         rect_right.w=extremeBg_right_rect.w;
         rect_right.h=extremeBg_right_rect.h;
         if(bar->layout.orientation==UI_ORIENTATION_HORIZONTAL){
            rect_right.x=end_bg;
            rect_right.y=bg_rect.y;

         }
         else{
            rect_right.x=bg_rect.x;
            rect_right.y=end_bg;
         }
         draw_extrem_ValueBar(main_tex,rect_right,extremeBg_right_rect,z_index);
     }

     //Get or Make the Target Texture of ValueBar
     SDL_Texture* new_bar_tex=NULL;
     SDL_Rect rect_tex={0,0,bar->layout.max_width,bar->layout.max_height};
     SDL_Rect rect_world={bar_rect.x,bar_rect.y,bar->layout.max_width,bar->layout.max_height};

     Rendered_ValueBars* last_barRendered=ui_sys->get_saved_valueBar_texture(bar->visuals.spriteStyle.saved_texture);
     SDL_Texture* initial_texture=SDL_GetRenderTarget(main_render);
     bool require_redraw=true;
     bool require_save=false;
     if(last_barRendered!=NULL){
         new_bar_tex=last_barRendered->tex;
     }
     if(new_bar_tex!=NULL && bar->state.last_value==bar->state.value_bar){
           actual_pos=end_bg;
           require_redraw=false;
     }
     bar->state.last_value=bar->state.value_bar;
     if(new_bar_tex==NULL){
        require_save=true;
        new_bar_tex=SDL_CreateTexture(main_render,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,bar->layout.max_width,bar->layout.max_height);
        SDL_SetTextureBlendMode(new_bar_tex,SDL_BLENDMODE_BLEND);
     }

     SDL_SetRenderTarget(main_render,new_bar_tex);
     if(require_redraw){
          SDL_SetRenderDrawColor(main_render,0,0,0,0);
          SDL_RenderClear(main_render);
     }

     //Draw the Bar and Bg Sprites
     while(actual_pos<end_bg){
         SDL_Rect target_rect;
         SDL_Rect bg_target_rect;
         uint16_t limit_posSprite=0;
         if(bar->layout.orientation==UI_ORIENTATION_HORIZONTAL){
            limit_posSprite=actual_pos+ref_rect.w;
            target_rect.x=actual_pos-bar_rect.x;
            target_rect.y=0;
            target_rect.w=ref_rect.w;
            target_rect.h=ref_rect.h;
            bg_target_rect.x=actual_pos-bg_rect.x;
            bg_target_rect.y=0;
            bg_target_rect.w=centerBg_rect.w;
            bg_target_rect.h=centerBg_rect.h;
         }
         else{
            limit_posSprite=actual_pos+ref_rect.h;
            target_rect.x=0;
            target_rect.y=actual_pos-bar_rect.y;
            target_rect.w=ref_rect.w;
            target_rect.h=ref_rect.h;
            bg_target_rect.x=0;
            bg_target_rect.y=actual_pos-bg_rect.y;
            bg_target_rect.w=centerBg_rect.w;
            bg_target_rect.h=centerBg_rect.h;
         }
         uint16_t target_sprite=0xFFFF;
         if(centerBg_rect.w!=0 && centerBg_rect.h!=0){
            SDL_RenderCopy(main_render,main_tex,&centerBg_rect,&bg_target_rect);
         }

         if(actual_pos>=end_pos){
            bar_finished=true;
         }
         if(bar_finished==false){

             uint16_t dif_end=limit_posSprite-end_pos;
             if(dif_end>0){
                 float out_porcent=(float)dif_end/(float)target_size;
                 if(out_porcent>=0.3){
                     target_sprite=bar->visuals.spriteStyle.sprites_bar[VALUEBAR_STATE_MEDIUM];
                 }
                 else if(out_porcent>=0.7){
                   target_sprite=bar->visuals.spriteStyle.sprites_bar[VALUEBAR_STATE_LOW];
                 }
                 else{
                     target_sprite=bar->visuals.spriteStyle.sprites_bar[VALUEBAR_STATE_COMPLETE];

                 }
             }
         }

         SDL_Rect rect_sprite=texture_sys.get_RectSprite(target_sprite);
         actual_pos+=target_size;
         if(rect_sprite.w==0 && rect_sprite.h==0){
            continue;
         }

         SDL_RenderCopy(main_render,main_tex,&rect_sprite,&target_rect);
     }

     SDL_SetRenderTarget(main_render,initial_texture);

     //Send the Request for draw the Bar Texture
     SDL_Point pt;
     pt.x=rect_tex.x*0.5;
     pt.y=rect_tex.y*0.5;
     RenderCommand cmd;
     cmd.angle=0;
     cmd.flipped=false;
     cmd.rect_sprite=rect_tex;
     cmd.rect_world=rect_world;
     cmd.use_color=false;
     cmd.z_index=z_index;
     cmd.pivot=pt;
     cmd.tex_id=new_bar_tex;
     render_queue.push_back(cmd);
     if(new_bar_tex!=NULL &&require_save){
          bar->visuals.spriteStyle.saved_texture=ui_sys->save_valueBar_texture(new_bar_tex,rect_tex,rect_world);
     }
     return true;
}

//Draw a ScrollBar
void Render_DrawSystem::draw_scrollBar(ScrollBar* scroll,SDL_Rect rect_container,int8_t z_index){
     SDL_Rect rect_scroll;
     SDL_Rect rect_bar;
     SDL_Rect left_btn;
     SDL_Rect right_btn;
     uint16_t sz_btns=scroll->layout.size_buttons;
     left_btn.w=sz_btns;
     left_btn.h=sz_btns;
     bool is_disabled=scroll->visual.actual_state==UI_STATE_DISABLED;
     right_btn.w=sz_btns;
     right_btn.h=sz_btns;
     rect_scroll.w=scroll->layout.max_width_Bg;
     rect_scroll.h=scroll->layout.max_height_bg;
     rect_bar.w=scroll->layout.width_bar;
     rect_bar.h=scroll->layout.height_bar;

     if(scroll->layout.orientation==UI_ORIENTATION_HORIZONTAL){
         rect_scroll.x=rect_container.x+scroll->layout.size_buttons;
         rect_scroll.y=(rect_container.y+rect_container.h)-rect_scroll.h;
         rect_bar.y=rect_scroll.y;
         rect_bar.x=rect_scroll.x+(scroll->desplacement*(rect_scroll.w-rect_bar.w));
         right_btn.x=(rect_scroll.x+rect_scroll.w);
         right_btn.y=rect_scroll.y;
         left_btn.x=rect_container.x;
         left_btn.y=rect_scroll.y;
     }
     else{
         rect_scroll.x=(rect_container.x+rect_container.w)-rect_scroll.w;
         rect_scroll.y=rect_container.y+scroll->layout.size_buttons;
         rect_bar.y=rect_scroll.y+(scroll->desplacement*(rect_scroll.h-rect_bar.h));
         rect_bar.x=rect_scroll.x;
         right_btn.x=rect_scroll.x;
         right_btn.y=(rect_scroll.y+rect_scroll.h);
         left_btn.x=rect_scroll.x;
         left_btn.y=rect_container.y;
     }

     RenderCommand cmd_scroll,cmd_bar,cmd_left_btn,cmd_right_btn;
     cmd_scroll.tex_id=NULL;
     cmd_scroll.color=scroll->visual.colorStyle.bg_color;
     cmd_scroll.rect_world=rect_scroll;
     cmd_scroll.z_index=z_index+1;
     cmd_scroll.use_color=true;
     cmd_scroll.render_border=RENDER_BORDER_NONE;
     cmd_bar.tex_id=NULL;
     cmd_bar.color=scroll->visual.colorStyle.bar_colors[scroll->visual.actual_state];
     cmd_bar.rect_world=rect_bar;
     cmd_bar.z_index=z_index+2;
     cmd_bar.use_color=true;
     cmd_bar.render_border=RENDER_BORDER_NONE;

     bool use_color=true;
     SDL_Rect rect_sprite_btns;
     textureManager_system texture_sys=EngineContext::get().get_texture_sys();
     SDL_Texture* tex_btns=texture_sys.get_texture_fromSprite(rect_sprite_btns,scroll->visual.buttons_sprite);
     if(tex_btns!=NULL){
        use_color=false;
     }
     cmd_left_btn.tex_id=tex_btns;
     cmd_left_btn.rect_sprite=rect_sprite_btns;
     cmd_left_btn.angle=0;
     cmd_left_btn.flipped=false;
     cmd_left_btn.color=scroll->visual.colorStyle.buttons_color;
     cmd_left_btn.rect_world=left_btn;
     cmd_left_btn.z_index=z_index+3;
     cmd_left_btn.use_color=use_color;
     cmd_left_btn.render_border=RENDER_BORDER_NONE;

     cmd_right_btn.angle=0;
     cmd_right_btn.flipped=false;
     cmd_right_btn.tex_id=tex_btns;
     cmd_right_btn.rect_sprite=rect_sprite_btns;
     cmd_right_btn.color=scroll->visual.colorStyle.buttons_color;
     cmd_right_btn.rect_world=right_btn;
     cmd_right_btn.z_index=z_index+3;
     cmd_right_btn.use_color=use_color;
     cmd_right_btn.render_border=RENDER_BORDER_NONE;
     if(is_disabled){
        cmd_right_btn.color=scroll->visual.colorStyle.bar_colors[UI_STATE_DISABLED];
        cmd_left_btn.color=scroll->visual.colorStyle.bar_colors[UI_STATE_DISABLED];

     }
     render_queue.push_back(cmd_scroll);
     render_queue.push_back(cmd_bar);
     render_queue.push_back(cmd_left_btn);
     render_queue.push_back(cmd_right_btn);

}
//Draw the Sprite Composer
void Render_DrawSystem:: draw_spriteComposer(uint16_t index_entity,int8_t z_index,float centerX,float centerY,float angle,float initial_angle,bool flipped){

  textureManager_system texture_sys=EngineContext::get().get_texture_sys();
  SpriteComposer_System* composer_sys=EngineContext::get().get_scene().get_SpriteComposer_sys();
  if(composer_sys==NULL){
     return;
  }
  SpriteComposer_Data* composer_spr=composer_sys->get_spriteComposer(index_entity);
  if(composer_spr==NULL){
      return;
  }


  float total_angle=angle;
  if(initial_angle!=0){
     total_angle=fmod(angle+(-initial_angle),360.0);
     if(total_angle<0){
         total_angle+=360;
     }
  }
  float rad=Math_G::to_rad(total_angle);
  float sin=Math_G::Sin(Math_G::to_rad(total_angle));
  float cos=Math_G::Cos(Math_G::to_rad(total_angle));
  SDL_Texture* main_tex=NULL;
  for(SpriteComposer_Item sprite:composer_spr->sprites){
      float offsetx=sprite.offsetX;
      float offsety=sprite.offsetY;
      uint16_t index_sprite=sprite.id_sprite;
      SDL_Rect rect_sprite;
      if(main_tex==NULL){
          main_tex=texture_sys.get_texture_fromSprite(rect_sprite,index_sprite);
          if(main_tex==NULL){
             continue;
          }
      }
      else{
          rect_sprite=texture_sys.get_RectSprite(index_sprite);
      }

      SDL_Rect rect_obj;
      float rotatedOffsetX=(offsetx*cos)-(offsety*sin);
      float rotatedOffsetY=(offsetx*sin)+(offsety*cos);
      rect_obj.w=rect_sprite.w;
      rect_obj.h=rect_sprite.h;
      rect_obj.x=(centerX+rotatedOffsetX)-(rect_sprite.w*0.5);
      rect_obj.y=(centerY+rotatedOffsetY)-(rect_sprite.h*0.5);

      SDL_Point point_pivot;
      point_pivot.x=rect_sprite.w*0.5;
      point_pivot.y=rect_sprite.h*0.5;
      uint16_t color=0;
      render_queue.push_back({
        main_tex,
        rect_obj,
        rect_sprite,
        color,
        point_pivot,
        total_angle,
        z_index,
        false,
        flipped,
        RENDER_BORDER_NONE
       });
       std::stable_sort(render_queue.begin(),render_queue.end(),[](const RenderCommand&a, const RenderCommand& b){
            return a.z_index<b.z_index;
       });
  }

}

//Draw a UI with Sprite Composer
void Render_DrawSystem::draw_UiSpriteComposer(uint16_t index_entity,int8_t z_index,float centerX,float centerY,SDL_Rect& rect_composer){

  SpriteComposer_System* composer_sys=EngineContext::get().get_scene().get_SpriteComposer_sys();
  if(composer_sys==NULL){
     return;
  }
  textureManager_system texture_sys=EngineContext::get().get_texture_sys();
  SpriteComposer_Data* composer_spr=composer_sys->get_spriteComposer(index_entity);
  if(composer_spr==NULL){
      return;
  }
  SDL_Texture* main_tex=NULL;
  for(SpriteComposer_Item sprite:composer_spr->sprites){
      float offsetx=sprite.offsetX;
      float offsety=sprite.offsetY;
      uint16_t index_sprite=sprite.id_sprite;
      SDL_Rect rect_sprite;
      if(main_tex==NULL){
         main_tex=texture_sys.get_texture_fromSprite(rect_sprite,index_sprite);
         if(main_tex==NULL){
             continue;
         }
      }
      else{
           rect_sprite=texture_sys.get_RectSprite(index_sprite);
      }

      SDL_Rect rect_obj;
      rect_obj.w=rect_sprite.w;
      rect_obj.h=rect_sprite.h;
      rect_obj.x=(centerX+offsetx)-(rect_sprite.w*0.5);
      rect_obj.y=(centerY+offsety)-(rect_sprite.h*0.5);
      SDL_Point point_pivot;
      point_pivot.x=rect_sprite.w*0.5;
      point_pivot.y=rect_sprite.h*0.5;
      uint16_t color=0;
      render_queue.push_back({
        main_tex,
        rect_obj,
        rect_sprite,
        color,
        point_pivot,
        0,
        z_index,
        false,
        false,
        RENDER_BORDER_NONE
       });
  }

}

//Draw the Tilemap
void  Render_DrawSystem::draw_tilemap(System_TileMap* tilemap,Camera2D* cam){
    if(redraw==REDRAW_ENTITIES && bg_texture!=NULL){
        SDL_RenderCopy(main_render,bg_texture,NULL,NULL);
        return;
    }
    SDL_Texture* initial_target=SDL_GetRenderTarget(main_render);
    if(bg_texture!=NULL){
        SDL_SetRenderTarget(main_render,bg_texture);
    }
    SDL_SetRenderDrawColor(main_render,0,0,0,255);
    SDL_RenderClear(main_render);
    float left_cam=cam->getLeft();
    float right_cam=cam->getRight();
    float top_cam=cam->getTop();
    float bottom_cam=cam->getBottom();
    uint32_t tiles_size=tilemap->get_tiles_size();
    int32_t layer_width=static_cast<int32_t>(tilemap->get_width_layer(0));
    int32_t layer_height=static_cast<int32_t>(tilemap->get_height_layer(0));
    uint8_t layers_count=tilemap->get_layers_count();
    uint32_t min_col=std::max(0,static_cast<int32_t>(std::floor(left_cam/tiles_size)));
    uint32_t max_col=std::min(layer_width-1,static_cast<int32_t>(std::floor(right_cam/tiles_size)));
    uint32_t min_row=std::max(0,static_cast<int32_t>(std::floor(bottom_cam/tiles_size)));
    uint32_t max_row=std::min(layer_width-1,static_cast<int32_t>(std::floor(top_cam/tiles_size)));
    if(max_col>=layer_width){
       max_col=layer_width-1;
    }
    if(max_row>=layer_height){
         max_row=layer_height-1;
    }
    textureManager_system texture_sys=EngineContext::get().get_texture_sys();
    for(uint32_t row=min_row;row<=max_row;row++){
       uint32_t row_offset=row*layer_width;
       for(uint32_t column=min_col;column<=max_col;column++){
          float world_x=static_cast<float>(column*tiles_size);
          float world_y=static_cast<float>(row*tiles_size);
          float screen_x=world_x-left_cam;
          float screen_y=world_y-bottom_cam;
          SDL_Rect rect_tile;
          rect_tile.x=screen_x;
          rect_tile.y=screen_y;
          rect_tile.w=tiles_size;
          rect_tile.h=tiles_size;
          for(uint8_t layer_index=0;layer_index<layers_count;layer_index++){
             uint16_t sprite_id=tilemap->get_sprite_tile(layer_index,row_offset+column);
             if(sprite_id==0){
                 continue;
             }
             sprite_id=sprite_id-1;
             SDL_Rect rect_sprite;
             SDL_Texture* tex=texture_sys.get_texture_fromSprite(rect_sprite,sprite_id);
             if(tex!=NULL){
                  SDL_RenderCopy(main_render,tex,&rect_sprite,&rect_tile);
             }
             else{
                  SDL_SetRenderDrawColor(main_render,255,255,255,255);
                  SDL_RenderFillRect(main_render,&rect_tile);
              }

          }
       }
    }
    SDL_SetRenderTarget(main_render,initial_target);
    if(bg_texture!=NULL){
        SDL_RenderCopy(main_render,bg_texture,NULL,NULL);
    }

}

//Request Draw  a ValueBar
void Render_DrawSystem::request_ValueBar(uint16_t bg_color,uint16_t bar_color,uint16_t bar_w,uint16_t bar_h,float val,uint16_t px,uint16_t py,uint8_t bar_orientation,float life_time,float desplz_x,float desplz_y){

   SDL_Rect bg_rect={px,py,bar_w,bar_h};
   SDL_Rect bar_rect={px,py,bar_w,bar_h};
   if(bar_orientation=UI_ORIENTATION_HORIZONTAL){
       bar_rect.w=bg_rect.w*val;
   }
   else{
      bar_rect.h=bg_rect.h*val;
   }
   RenderCommand cmd_bg;
   RenderCommand cmd_bar;
   cmd_bg.color=bg_color;
   cmd_bg.rect_world=bg_rect;
   cmd_bg.use_color=true;
   cmd_bg.z_index=0;
   cmd_bg.tex_id=NULL;
   cmd_bar.color=bar_color;
   cmd_bar.rect_world=bar_rect;
   cmd_bar.use_color=true;
   cmd_bar.z_index=1;
   cmd_bar.render_border=RENDER_BORDER_NONE;
   cmd_bar.tex_id=NULL;
   RenderRequest request_bg,request_bar;
   request_bg.cmd=cmd_bg;
   request_bg.count_time=0;
   request_bg.desplz_x=desplz_x;
   request_bg.desplz_y=desplz_y;
   request_bg.last_x=px;
   request_bg.last_y=py;
   request_bg.time_draw=life_time;
   request_bg.dinamic_text_ptr=NULL;
   request_bar.cmd=cmd_bar;
   request_bar.count_time=0;
   request_bar.desplz_x=desplz_x;
   request_bar.desplz_y=desplz_y;
   request_bar.last_x=px;
   request_bar.last_y=py;
   request_bar.time_draw=life_time;
   request_bar.dinamic_text_ptr=NULL;

   user_UI_requests.push_back(request_bg);
   user_UI_requests.push_back(request_bar);
}

//Request draw a Icon
void Render_DrawSystem::request_icon(uint16_t sprite_id,uint16_t px,uint16_t py,float life_time,float desplz_x,float desplz_y){

  textureManager_system texture_sys=EngineContext::get().get_texture_sys();
  SDL_Rect rect_sprite;
  SDL_Texture* texture_target=texture_sys.get_texture_fromSprite(rect_sprite,sprite_id);
  if(texture_target==NULL){
     return;
  }
  SDL_Rect rect_world={px,py,rect_sprite.w,rect_sprite.h};
  RenderCommand cmd;
  SDL_Point pivot={rect_sprite.w*0.5,rect_sprite.h*0.5};
  cmd.rect_sprite=rect_sprite;
  cmd.rect_world=rect_world;
  cmd.tex_id=texture_target;
  cmd.angle=0;
  cmd.color=0;
  cmd.flipped=false;
  cmd.use_color=false;
  cmd.z_index=0;
  cmd.render_border=RENDER_BORDER_NONE;
  cmd.pivot=pivot;
  RenderRequest request;
  request.cmd=cmd;
  request.count_time=0.0f;
  request.time_draw=life_time;
  request.desplz_x=desplz_x;
  request.desplz_y=desplz_y;
  request.dinamic_text_ptr=NULL;
  request.last_x=px;
  request.last_y=py;
  user_UI_requests.push_back(request);

}
//Request Draw a Text
void Render_DrawSystem::request_text(std::string text,uint16_t px,uint16_t py,uint8_t font_id,uint16_t color,uint8_t align,float life_time,float desplz_x,float desplz_y){
   Fonts_System font_sys=EngineContext::get().get_font_sys();
   Bitmap_Font* font=font_sys.get_font(font_id);
   if(font==NULL){
     return;
   }
   Dinamic_Text* dinamic_target=EngineContext::get().get_font_sys().get_Available_DinamicText();
   if(dinamic_target==NULL){
      return;
   }
   SDL_Texture* initial_target=SDL_GetRenderTarget(main_render);
   SDL_Texture* Text_texture=dinamic_target->tex;
   uint16_t pos_x=0;
   SDL_Texture* font_tex=font->get_texture();
   if(font_tex==NULL){
       return;
   }
   SDL_SetRenderTarget(main_render,Text_texture);
   SDL_SetRenderDrawColor(main_render,0,0,0,0);
   SDL_RenderClear(main_render);
   if(align!=LABEL_ALIGN_LEFT){
      uint16_t text_w=font->get_expected_width(text);
      uint16_t dif=dinamic_target->text_rect.w-text_w;

      if(align==LABEL_ALIGN_RIGHT){
        pos_x+=dif;
      }
      else{
        pos_x+=(dif*0.5);
      }
   }
   for(uint8_t i=0;i<text.length();i++){
       Glyph* letter=font->get_letter(text[i],FONT_VARIANT_NORMAL);
       if(letter==NULL){
          continue;
       }
       SDL_Rect pos_rect={pos_x,0,letter->w,letter->h};
       SDL_Rect letter_rect={letter->x,letter->y,letter->w,letter->h};
       SDL_RenderCopy(main_render,font_tex,&letter_rect,&pos_rect);
       pos_x+=letter->w;
   }
   SDL_SetRenderTarget(main_render,initial_target);
   dinamic_target->available=false;
   RenderRequest request;
   request.dinamic_text_ptr=dinamic_target;
   SDL_Rect rect_text=dinamic_target->text_rect;
   RenderCommand cmd;
   SDL_Rect world_rect={px,py,rect_text.w,rect_text.h};
   SDL_Rect texture_rect=rect_text;
   cmd.use_color=true;
   cmd.color=color;
   cmd.angle=0;
   cmd.flipped=false;
   cmd.z_index=0;
   cmd.render_border=RENDER_BORDER_NONE;
   cmd.rect_world=world_rect;
   cmd.rect_sprite=texture_rect;
   cmd.tex_id=Text_texture;
   request.count_time=0.0f;
   request.time_draw=life_time;
   request.cmd=cmd;
   request.desplz_x=desplz_x;
   request.desplz_y=desplz_y;
   request.last_x=world_rect.x;
   request.last_y=world_rect.y;
   user_UI_requests.push_back(request);
}

//Request Draw a Line On World Scene
void Render_DrawSystem::request_line(uint16_t color,float x1,float x2,float y1,float y2,uint16_t thick){

     RenderLineCommand line_cmd;
     line_cmd.line_color=color;
     line_cmd.thick=thick;
     line_cmd.x1=x1;
     line_cmd.x2=x2;
     line_cmd.y1=y1;
     line_cmd.y2=y2;
     lines_requests.push_back(line_cmd);
}

//The Windows has Resize
void Render_DrawSystem::On_WindowResize(uint16_t new_w,uint16_t new_h){

   SDL_DestroyTexture(bg_texture);
   bg_texture=SDL_CreateTexture(main_render,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,new_w,new_h);
   redraw=REDRAW_ALL;
}


//Get the Windows
SDL_Window* Render_DrawSystem::get_win(){
   return main_win;
}

//Get the SDL Render of the Windows
SDL_Renderer* Render_DrawSystem::get_win_render(){
  return main_render;
}

//Exposed Functions to Lua
int Render_DrawSystem::lua_request_text(lua_State* L){
   std::string text=string(lua_tostring(L,1));
   float px=(float) lua_tonumber(L,2);
   float py=(float) lua_tonumber(L,3);
   uint8_t fontid=static_cast<uint8_t>(lua_tointeger(L,4));
   uint16_t color=static_cast<uint16_t>(lua_tointeger(L,5));
   uint8_t align=static_cast<uint8_t>(lua_tointeger(L,6));
   float life_time=(float) lua_tonumber(L,7);
   float desplzVel_x=(float) lua_tonumber(L,8);
   float desplzVel_y=(float) lua_tonumber(L,9);
   EngineContext::get().get_drawContext().request_text(text,px,py,fontid,color,align,life_time,desplzVel_x,desplzVel_y);
   return 0;
}
int Render_DrawSystem:: lua_request_Icon(lua_State* L){
   float px=(float) lua_tonumber(L,1);
   float py=(float) lua_tonumber(L,2);
   uint16_t spriteId=static_cast<uint16_t>(lua_tointeger(L,3));
   float life_time=(float) lua_tonumber(L,4);
   float desplzVel_x=(float) lua_tonumber(L,5);
   float desplzVel_y=(float) lua_tonumber(L,6);
   EngineContext::get().get_drawContext().request_icon(spriteId,px,py,life_time,desplzVel_x,desplzVel_y);
   return 0;
}
int Render_DrawSystem:: lua_request_line(lua_State* L){
    float x1=(float)lua_tonumber(L,1);
    float x2=(float)lua_tonumber(L,2);
    float y1=(float)lua_tonumber(L,3);
    float y2=(float)lua_tonumber(L,4);
    uint16_t color=static_cast<uint16_t>(lua_tointeger(L,5));
    EngineContext::get().get_drawContext().request_line(color,x1,x2,y1,y2,1);
    return 0;
}
int Render_DrawSystem:: lua_request_ValueBar(lua_State* L){
    uint16_t colorbg=static_cast<uint16_t>(lua_tointeger(L,1));
    uint16_t colorbar=static_cast<uint16_t>(lua_tointeger(L,2));
    uint16_t wbg=static_cast<uint16_t>(lua_tointeger(L,3));
    uint16_t hbg=static_cast<uint16_t>(lua_tointeger(L,4));
    float value=(float)lua_tonumber(L,5);
    float px=(float)lua_tonumber(L,6);
    float py=(float)lua_tonumber(L,7);
    uint8_t orientation=static_cast<uint8_t>(lua_tointeger(L,8));
    float life_time=(float)lua_tonumber(L,9);
    float desplzMov_x=(float)lua_tonumber(L,10);
    float desplzMov_y=(float)lua_tonumber(L,11);

    EngineContext::get().get_drawContext().request_ValueBar(colorbg,colorbar,wbg,hbg,value,px,py,orientation,life_time,desplzMov_x,desplzMov_y);
    return 0;

}

