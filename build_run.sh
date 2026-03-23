clear
clear

bash build.sh

if [ $? -eq 0 ]; then
    bash run.sh
else
    echo "Compilation failed"
fi

