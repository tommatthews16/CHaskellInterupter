factorial :: Int -> Int
factorial 0 = 1
factorial x = x * factorial (x - 1)

isert :: [Int] -> Int -> [Int]
isert [] var = [var]
isert (x:xs) var = if var < x then var:x:xs else x:(isert xs var)

sort2 :: [Int] -> [Int]
sort2 [] = []
sort2 (x:xs) = isert (sort2 xs) x

largestNum :: [Int] -> Int
largestNum [] = 0
largestNum (x:xs) = if x > largestNum xs then x else largestNum xs

contains :: [String] -> String -> Bool
contains [] var = False
contains (x:xs) var = if x == var then True else contains xs var

isSet :: [String] -> Bool
isSet [] = True
isSet (x:xs) = if contains xs x then False else isSet xs

main :: IO ()
main = do
    putStrLn "Factorial test..."
    let testNum = 5
    putStrLn ("Factorial of " ++ show testNum ++ " is " ++ show factorial testNum)
    putStrLn ""
    putStrLn "Sort test..."
    let list = [1,9,11,6,2,7,4,3]
    putStrLn ("Original List: " ++ show list)
    putStrLn ("Sorted List: " ++ show sort2 list)
    putStrLn ""
    putStrLn "Largest num test..."
    let list2 = [0, 2, 4, 6]
    putStrLn ("List: " ++ show list2)
    putStrLn ("Largest Num in list: " ++ show largestNum list2)
    putStrLn ""
    putStrLn "Contains test..."
    let list3 = ["AV", "BA", "CL"]
    let test1 = "BA"
    let test2 = "AJ"
    putStrLn ("Test set: " ++ show list3)
    putStrLn ("Testing with " ++ show test1 ++ ": " ++ show contains list3 test1)
    putStrLn ("Testing with " ++ show test2 ++ ": " ++ show contains list3 test2)
    putStrLn ""
    putStrLn "Is Set test..."
    let list4 = ["A", "B", "C", "D", "E"]
    let list5 = ["A", "C", "D", "A", "F"]
    putStrLn ("Testing with " ++ show list4 ++ ": " ++ show isSet list4)
    putStrLn ("Testing with " ++ show list5 ++ ": " ++ show isSet list5)
