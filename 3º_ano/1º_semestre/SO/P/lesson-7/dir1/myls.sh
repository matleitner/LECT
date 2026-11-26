myls()
{
ls -ltrh
}


myls



myls | wc -l 




echo "#######################"



f1() {
  for file in $*
  do 
      echo $file
  done

}


f1 ala.txt a 
