# dd1324-ht26
This repo contains the final lab.


ls -l gives us

-rw-rw-rw- 1 codespace codespace 1258676 Dec  8 08:53 baboon.ascii.pgm
-rw-rw-rw- 1 codespace codespace 1472341 Dec  9 21:28 baboon.ascii.pgm.zip
-rw-rw-rw- 1 codespace codespace  360397 Dec  8 08:53 mona_lisa.ascii.pgm
-rw-rw-rw- 1 codespace codespace  338184 Dec  9 21:22 mona_lisa.ascii.pgm.zip
-rw-rw-rw- 1 codespace codespace 1264993 Dec  8 08:53 mountain.ascii.pgm
-rw-rw-rw- 1 codespace codespace 1472802 Dec  9 21:27 mountain.ascii.pgm.zip
-rw-rw-rw- 1 codespace codespace 1264988 Dec  9 15:43 saturn.ascii.pgm
-rw-rw-rw- 1 codespace codespace  871573 Dec  9 21:34 saturn.ascii.pgm.zip


(compressed file size) / (original file size):
baboon      1.170
mona_lisa   0.938
mountain    1.164
saturn      0.689

We see that the compression rate is in the right direction for saturn and baboon, but not for other two. That is because there are not enough consecutive integers in those images. That is, the entropy is higher.

# Increasing Compression Rate
- Change the compress_line function so that a compressed sequence can span over a line break.

- Check if the transpose (rotation of the image 90 degrees) is getting better compression. (the mountain-pgm, perhaps get better) 

- We represent the picture with 11 different, chars but store the data in ints (32 bits). In theory it would only be required 4 bit to store 16 numbers, which would shrink the size with more than 80%.

- Perhaps it would be easier to compress long sequences of the same number if the file was stored in binary. I don't know how the encoding would work.


# How to run
If you have the repo, structured as in the github codespace gulinder/dd1324-ht26 you compile the project:

    make
    
And you run the zipper as follows:

    ./bin/zipper data/saturn.ascii.pgm

This will create the file /data/saturn-ascii.pgm.zip. To decompress and view this zip we run

    ./bin/viewer data/saturn.ascii.pgm.zip 12

