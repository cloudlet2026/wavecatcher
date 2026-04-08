#!/bin/bash
out_dir="dat_txt"                 # 指定输出目录
mkdir -p "$out_dir"            # 若目录不存在则自动创建

for dat in *_raw.dat; do
	    prefix=${dat%_raw.dat}
		    ../bin/WaveDemo_x743 --read-raw "$dat" > "$out_dir/${prefix}_raw.txt"
		        echo "converted $dat  ->  ../$out_dir/${prefix}_raw.txt"
		done
