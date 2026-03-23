module Main where

import Data.List
import Data.Maybe
import Control.Monad
import qualified Data.Map as Map
import System.IO

-- Basic function definitions and pattern matching
basicFunctions :: IO ()
basicFunctions = do
    putStrLn $ "Basic function test: " ++ show (add 5 3)
    putStrLn $ "Pattern matching: " ++ show (factorial 5)
    putStrLn $ "Guards test: " ++ show (guardTest 15)
    putStrLn $ "Where clause: " ++ show (pythagoras 3 4)
  where
    add x y = x + y
    factorial 0 = 1
    factorial n = n * factorial (n - 1)
    guardTest x
      | x < 10 = "Less than 10"
      | x < 20 = "Less than 20"
      | otherwise = "Greater or equal to 20"
    pythagoras a b = hypotenuse
      where hypotenuse = sqrt (a * a + b * b)

-- Type definitions and algebraic data types
typeTests :: IO ()
typeTests = do
    putStrLn $ "Custom type: " ++ show testPerson
    putStrLn $ "Maybe type: " ++ show (safeDivide 10 2)
    putStrLn $ "Either type: " ++ show (eitherTest 15)
    putStrLn $ "Complex ADT: " ++ show (eval testExpr)
  where
    data Person = Person String Int deriving Show
    testPerson = Person "John" 30

    safeDivide :: Int -> Int -> Maybe Int
    safeDivide _ 0 = Nothing
    safeDivide x y = Just (x `div` y)

    eitherTest :: Int -> Either String Int
    eitherTest x = if x > 10 
                   then Right x 
                   else Left "Too small"

    data Expr = Lit Int
              | Add Expr Expr
              | Mul Expr Expr
              deriving Show

    eval :: Expr -> Int
    eval (Lit n) = n
    eval (Add e1 e2) = eval e1 + eval e2
    eval (Mul e1 e2) = eval e1 * eval e2

    testExpr = Add (Lit 5) (Mul (Lit 3) (Lit 2))

-- Higher order functions
higherOrderTests :: IO ()
higherOrderTests = do
    putStrLn $ "Map test: " ++ show (map (*2) [1..5])
    putStrLn $ "Filter test: " ++ show (filter even [1..10])
    putStrLn $ "Fold test: " ++ show (foldl (+) 0 [1..5])
    putStrLn $ "Custom HOF: " ++ show (applyTwice (*2) 4)
  where
    applyTwice :: (a -> a) -> a -> a
    applyTwice f x = f (f x)

-- Type classes
typeClassTests :: IO ()
typeClassTests = do
    putStrLn $ "Custom typeclass: " ++ show (stringify testBox)
    putStrLn $ "Functor test: " ++ show (fmap (*2) testBox)
    putStrLn $ "Multiple constraints: " ++ show (addAndShow 5 3)
  where
    data Box a = Box a deriving (Show, Functor)
    testBox = Box 42

    class Stringify a where
        stringify :: a -> String

    instance Stringify (Box Int) where
        stringify (Box x) = "Box containing " ++ show x

    addAndShow :: (Num a, Show a) => a -> a -> String
    addAndShow x y = show (x + y)

-- Monads
monadTests :: IO ()
monadTests = do
    putStrLn $ "Maybe monad: " ++ show computation1
    putStrLn $ "List monad: " ++ show computation2
    putStrLn $ "Custom monad: " ++ show (runWriter computation3)
  where
    computation1 :: Maybe Int
    computation1 = do
        x <- Just 3
        y <- Just 4
        return (x + y)

    computation2 :: [(Int, Int)]
    computation2 = do
        x <- [1, 2]
        y <- [3, 4]
        return (x, y)

    newtype Writer a = Writer { runWriter :: (a, String) }
    
    instance Functor Writer where
        fmap f (Writer (x, log)) = Writer (f x, log)
    
    instance Applicative Writer where
        pure x = Writer (x, "")
        Writer (f, log1) <*> Writer (x, log2) = Writer (f x, log1 ++ log2)
    
    instance Monad Writer where
        Writer (x, log) >>= f = 
            let Writer (y, newLog) = f x
            in Writer (y, log ++ newLog)

    computation3 :: Writer Int
    computation3 = do
        return 42

-- Records
recordTests :: IO ()
recordTests = do
    putStrLn $ "Record test: " ++ show testStudent
    putStrLn $ "Record update: " ++ show updatedStudent
  where
    data Student = Student {
        studentName :: String,
        studentAge :: Int,
        studentGrades :: [Int]
    } deriving Show

    testStudent = Student "Alice" 20 [90, 85, 95]
    updatedStudent = testStudent { studentAge = 21 }

listCompTests :: IO ()
listCompTests = do
    putStrLn $ "Simple comprehension: " ++ show [x * 2 | x <- [1..5]]
    putStrLn $ "Filtered comprehension: " ++ show [x | x <- [1..20], even x]
    putStrLn $ "Multiple generators: " ++ show [(x,y) | x <- [1..3], y <- [4..6]]
    putStrLn $ "Nested comprehension: " ++ show [[x | x <- [1..y]] | y <- [1..5]]

-- Main function to run all tests
main :: IO ()
main = do
    putStrLn "=== Running Haskell Feature Tests ==="
    putStrLn "\n== Basic Functions =="
    basicFunctions
    putStrLn "\n== Type Tests =="
    typeTests
    putStrLn "\n== Higher Order Function Tests =="
    higherOrderTests
    putStrLn "\n== Type Class Tests =="
    typeClassTests
    putStrLn "\n== Monad Tests =="
    monadTests
    putStrLn "\n== Record Tests =="
    recordTests
