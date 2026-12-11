// Scripted background traffic for Gazebo Harmonic (gz-transport13).
#include <gz/transport/Node.hh>
#include <gz/msgs/clock.pb.h>
#include <gz/msgs/pose.pb.h>
#include <gz/msgs/boolean.pb.h>
#include <atomic>
#include <functional>
#include <chrono>
#include <cmath>
#include <iostream>
#include <thread>
#include <vector>
struct P { double x,y,yaw; };
constexpr double pi=3.141592653589793;
// Counterclockwise rounded rectangle, starting at bottom-left tangent.
P route(double t,double xmin,double ymin,double xmax,double ymax,double offset){
  constexpr double r=4.0, speed=1.25;
  double a=xmax-xmin-2*r,b=ymax-ymin-2*r,q=pi*r/2;
  double s=std::fmod(speed*t+offset,2*a+2*b+4*q);
  if(s<a){ return {xmin+r+s,ymin,0}; }s-=a;
  if(s<q){double u=-pi/2+s/r;return {xmax-r+r*cos(u),ymin+r+r*sin(u),u+pi/2};} s-=q;
  if(s<b){return {xmax,ymin+r+s,pi/2}; }s-=b;
  if(s<q){double u=s/r;return {xmax-r+r*cos(u),ymax-r+r*sin(u),u+pi/2};} s-=q;
  if(s<a){return {xmax-r-s,ymax,pi}; }s-=a;
  if(s<q){double u=pi/2+s/r;return {xmin+r+r*cos(u),ymax-r+r*sin(u),u+pi/2};} s-=q;
  if(s<b){return {xmin,ymax-r-s,-pi/2}; }s-=b;
  double u=pi+s/r;return {xmin+r+r*cos(u),ymin+r+r*sin(u),u+pi/2};
}
int main(){
 gz::transport::Node node;
 std::atomic<double> sim{-1};
 std::function<void(const gz::msgs::Clock&)> cb=[&](const gz::msgs::Clock &m){sim.store(m.sim().sec()+1e-9*m.sim().nsec());};
 if(!node.Subscribe("/world/AGV_world/clock",cb)){std::cerr<<"Clock subscription failed\n";return 1;}
 double last=-1;
 while(true){
  double t=sim.load();
  if(t>=0 && (last<0 || t<last || t-last>=0.05)){
   last=t;
   for(int i=0;i<2;++i){
    P p=i==0?route(t,-32,-2,2,32,0):route(t,-2,-32,32,2,0);
    gz::msgs::Pose req;req.set_name(i==0?"traffic_blue":"traffic_silver");
    req.mutable_position()->set_x(p.x);req.mutable_position()->set_y(p.y);req.mutable_position()->set_z(.025);
    req.mutable_orientation()->set_z(sin(p.yaw/2));req.mutable_orientation()->set_w(cos(p.yaw/2));
    gz::msgs::Boolean rep;bool result=false;
    if(!node.Request("/world/AGV_world/set_pose",req,500,rep,result)||!result||!rep.data()) {std::cerr<<"Pose request failed; check world and model names\n";return 2;}
   }
  }
  std::this_thread::sleep_for(std::chrono::milliseconds(10));
 }
}
