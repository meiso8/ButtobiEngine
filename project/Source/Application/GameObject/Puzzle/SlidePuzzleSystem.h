#pragma once

#include"RaySprite/RaySprite.h"
#include<memory>
#include"Puzzle.h"
#include"Camera.h"
#include"PuzzleObj.h"
#include"TextureFactory.h"
#include"../UI/Skip/Skip.h"
class SlidePuzzleSystem {
public:
    SlidePuzzleSystem(const int horizontal, const int vertical, TextureFactory::Handle handle,const bool showResult);
    ~SlidePuzzleSystem();
    void Initialize(const Vector3& pos, const float& rotY);
    static void InitStaticActiveFlag();
    void SetCurrentPtr();
    void Update(const Vector2& screenPos);
    void Draw();
    void DrawUI();
    void RayCastHit(RaySprite& ray);
    bool GetIsGameEnd() {
        return isEnd_;
    };
    void RegisterObj();
    PuzzleObj* GetPuzzleObj() {
        return puzzleObj_.get();
    };

    static Puzzle* GetCurrentPuzzle() { return currentPuzzle_; };

private:
    static Puzzle* currentPuzzle_;
    std::unique_ptr<Puzzle>puzzle_ = nullptr;
    std::unique_ptr<PuzzleObj>puzzleObj_ = nullptr;
    std::unique_ptr<Skip>skip_ = nullptr;

    bool isEnd_ = false;
    bool isSkip_ = false;
    bool isActive_ = false;
    float openPuzzleBoxTimer_ = 0.0f;
    float noActionTimer_ = 0.0f;
    //スキップボタンアクティブタイマー
    float skipActiveTimer_ = 0.0f;
};
