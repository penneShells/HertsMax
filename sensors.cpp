#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

#include "opencv2/objdetect.hpp"
#include "opencv2/highgui.hpp"
#include "opencv2/imgproc.hpp"
#include "opencv2/videoio.hpp"
#include <iostream>

using namespace std;
using namespace cv;

using namespace std::chrono_literals;

//subscribe to camera topic, publish faces

class Publisher : public rclcpp::Node

public:
	Publisher()
	: Node("publisher")
	{
		//create publisher node and timer
		publisher_ = this->create_publisher<std_msgs::msg::Int32MultiArray>("topic", 10);
		
		timer_ = this-> create_wall_timer(500ms, std::bind(&Publisher::publish_message, this));
	}
	
private:

	//function for facial detection from camera input, returns array of face coords
	//its up in the air whether or not this actually works, id say like a 60:40 chance
	//whats the deal with datatypes and/or airline food
	void faceDetector(int argc, const char** argv)
	{
		CommandLineParser parser(argc, argv,
								"{help h||}"
								"{face_cascade|haarcascade_frontalface_default.xml}|"
								"{camera|0|}");

		//load model from xml file
		String face_cascade_name = samples::findFile(parser.ger,String>("face_cascade"));

		//error handling
		if (!face_cascade.load(face_cascade_name)){
			return -1;
		}

		int camera_device = parser.get<int>("camera");
		VideoCapture capture;

		capture.open(camera_device);

		if(!capture.isOpened()){
			return -1;
		}

		Mat frame;

		//this is supposed to be a while loop but given the nature of the program
		//if and while function basically the same, just on different time scales methinks
		//because the whole program is looping with ros
		if(capture.read(frame)){
			if(frame.empty()){
				break;
			}
			//process frame and get array of faces
			//god i hope std::vector<Rect> is a readable format, terrifying data type right there
			Mat frame_grey;
			cvtColor(frame, frame_grey, COLOR_BGR2GRAY);
			equalizeHist(frame_grey, frame_grey)

			std::vector<Rect> faces;
			face_cascade.detectMultiScale(frame_grey, faces);

			return faces
		}	
	}


	void publishMessage()
	{
		//call all functions and publish data
		//still need data formatting
		auto message = std_msgs::msg::Int32MultiArray();
		
		//call functions for reading sensor data here
		//okay so this isnt a list its actually a literal rectangle. i hate c++ so much
		std::vector<Rect> faceList = faceDetector();
		//coords = x + width/2, y + height/2 (center of face)
		//iterate over rect, store as tuples
		
		std::vector<std::tuple<int, int>> formatted;

		if faceList.size() != 0{
			for (size_t i = 0; i < faceList.size(); i++){
				formatted.push_back({faceList[i].x +  (faceList[i].width / 2), faceList[i].y +  (faceList[i].height / 2)})
			}
		}
		

		//placeholder
		message.data = formmatted;
		
		publisher_->publish(message);
	}
		
	rclcpp::TimerBase::SharedPtr timer_;
	rclcpp::Publisher<std_msgs::msgLLString>::SharedPtr publisher_;
	



int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Publisher>());
  rclcpp::shutdown();
  return 0;
}
