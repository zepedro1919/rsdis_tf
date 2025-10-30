#!/usr/bin/env python3


from geometry_msgs.msg import Twist
from sensor_msgs.msg import CompressedImage
from std_msgs.msg import Float32

# Python libs
import sys, time

# numpy and scipy
import numpy as np


# OpenCV
import cv2

# Ros libraries

import rospy




# Pid
# from simple_pid import PID  # to install use pip3 install simple_pid e dps sudo apt update



class image_feature:


    def __init__(self):
        self.erro=0
        '''Initialize ros publisher, ros subscriber'''
        # topic where we publish
        self.image_pub = rospy.Publisher("/output/image/compressed",CompressedImage,queue_size = 1)
        # self.bridge = CvBridge()

        self.velocidade= rospy.Publisher('cmd_vel', Twist, queue_size=1)

        # subscribed Topic
        self.subscriber = rospy.Subscriber("/raspicam_node/image/compressed", CompressedImage, self.callback,  queue_size = 1)
       


    def callback(self, ros_data):

        #### direct conversion to CV2 ####
        np_arr = np.fromstring(ros_data.data, np.uint8)

        image_np = cv2.imdecode(np_arr, cv2.IMREAD_COLOR)

        img1 = cv2.resize(image_np,(160,120), interpolation = cv2.INTER_AREA)

        crop_img = img1[90:120, 30:130]
        pts_src = np.array([[25, 60,],[75, 60], [45, 0],[55, 0]])

        # Read destination image.
        im_dst = image_np
        # Four corners of the book in destination image.
        img2 = cv2.resize(im_dst,(160,120), interpolation = cv2.INTER_AREA)

        crop_img1= img2[90:120, 30:130]
        pts_dst = np.array([[30, 60],[80, 60],[40, 0],[55, 0]])

        # Calculate Homography
        h, status = cv2.findHomography(pts_src, pts_dst)

        # Warp source image to destination based on homography
        im_out = cv2.warpPerspective(crop_img, h, (crop_img1.shape[1],crop_img1.shape[0]))
    
        
      

        # img1 = cv2.resize(image_np,(160,120), interpolation = cv2.INTER_AREA)

        # crop_img = img1[90:120, 30:130]  #0:160

        # cv2.imshow('img32', crop_img)
        # cv2.imshow('img1', img)


        # convert np image to grayscale

        grayImage = cv2.cvtColor(im_out, cv2.COLOR_BGR2GRAY)

        # Gaussian blur
        blur = cv2.GaussianBlur(grayImage,(5,5),0)

        (thresh, blackAndWhiteImage) = cv2.threshold(blur, 34, 255, cv2.THRESH_BINARY_INV)

        _,contours,hierarchy = cv2.findContours(blackAndWhiteImage.copy(), 1, cv2.CHAIN_APPROX_NONE)

        # Find the biggest contour (if detected)

        if len(contours) > 0:
            c = max(contours, key=cv2.contourArea)
            M = cv2.moments(c)
            cx = int(M['m10']/M['m00'])
            cy = int(M['m01']/M['m00'])


        cv2.line(im_out,(cx,0),(cx,720),(255,0,0),1)
        cv2.line(im_out,(0,cy),(1280,cy),(255,0,0),1)

        cv2.drawContours(im_out, contours, -1, (0,255,0), 1)

        

        twist = Twist()
 
        #delta do erro 
        #negativo direita
        #positivo esquerda
        self.old_erro = self.erro
        self.erro = 50 - cx

        rospy.loginfo('cx = %d | oe = %d ! erro = %d ' , cx, self.old_erro,self.erro)

        PD= self.erro * 0.03 + (self.erro-self.old_erro) *0.15    #0.04 0.06|0.05    #0.03 0.06   novo 0.12
        # erro_x=self.erro

    
        
        twist.linear.x = 0.55     #0.55
        
        twist.angular.z = PD  
        self.velocidade.publish(twist)
       
                    
        # cv2.imshow('cv_img', blackAndWhiteImage)
        cv2.waitKey(1)

        #### Create CompressedIamge ####
        msg = CompressedImage()
        # msg.header.stamp = rospy.Time.now()
        msg.format = "jpeg"
        msg.data = np.array(cv2.imencode('.jpg',  im_out)[1]).tostring()
        # Publish new image
        self.image_pub.publish(msg)
        
        #self.subscriber.unregister()

def main(args):
    '''Initializes and cleanup ros node'''
    ic = image_feature()
    rospy.init_node('image_feature', anonymous=True)
    try:
        rospy.spin()
    except KeyboardInterrupt:
        print ("Shutting down ROS Image feature detector module")
    cv2.destroyAllWindows()

if __name__ == '__main__':
    main(sys.argv)
