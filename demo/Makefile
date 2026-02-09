# Simple CubeSlammer top level Makefile

all: fpsdemo bouncedemo robodemo

# The original Tesseract FPS demo
fpsdemo:
	make -C fps

# A ball bouncing around in terrain
bouncedemo:
	make -C bounce

# Demo that uses the FpsEntity class
robodemo:
	make -C robo

# 3D version of the classic brick busting game
#brickslamdemo:
#	make -C brickslam

# Other Possible demos:
# - dunjun (very simple dungeon crawler)
# - rekrace (racing game with smashing into things)
# - sstrat (simple war strategy  game)

clean:
	make -C fps clean
	make -C bounce clean
	make -C robo clean
#	make -C brickslam clean
